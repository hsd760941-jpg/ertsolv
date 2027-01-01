#include "calc_launcher.h"
#include "cards.h"
#include "config.h"
#include "earth_solver.h"
#include "numfmt.h"
#include "refs.h"
#include "render.h"
#include <gint/display.h>
#include <gint/keyboard.h>
#include <string.h>

enum {
    SCREEN_MENU = 0,
    SCREEN_HUBBLE,
    SCREEN_ESCAPE,
    SCREEN_DENSITY,
    SCREEN_REF,
    SCREEN_CARDS
};

/* All mutable state & scratch buffers live in static BSS (< 512 B stack rule). */
static int  g_screen = SCREEN_MENU;
static int  g_menu_sel = 0;
static int  g_focus = 0;
static char g_in[MAX_VARS][MAX_INPUT_LEN];
static int  g_in_len[MAX_VARS];
static int  g_has_res = 0;
static int  g_res_ok = 0;
static int  g_solved_idx = -1;
static char g_res_err[96];
static char g_res_line1[64];
static char g_res_line2[64];
static char g_num1[32];
static char g_num2[32];

static int  g_ref_idx = 0;
static int  g_ref_scroll = 0;
static int  g_card_idx = 0;
static char g_hdr_buf[48];

static void set_str(char *dst, int sz, const char *src)
{
    int i = 0;
    if (src) {
        while (src[i] && i + 1 < sz) {
            dst[i] = src[i];
            i++;
        }
    }
    dst[i] = '\0';
}

static void cat_str(char *dst, int sz, const char *src)
{
    int p = 0;
    while (p < sz - 1 && dst[p]) p++;
    int i = 0;
    while (src && src[i] && p + 1 < sz) {
        dst[p++] = src[i++];
    }
    dst[p] = '\0';
}

static void cat_int(char *dst, int sz, int v)
{
    char tmp[12];
    int n = 0;
    if (v <= 0) {
        tmp[n++] = '0';
    } else {
        while (v > 0 && n < 10) {
            tmp[n++] = (char)('0' + (v % 10));
            v /= 10;
        }
    }
    int p = 0;
    while (p < sz - 1 && dst[p]) p++;
    while (n > 0 && p + 1 < sz) {
        dst[p++] = tmp[--n];
    }
    dst[p] = '\0';
}

static void clear_fields(void)
{
    for (int i = 0; i < MAX_VARS; i++) {
        g_in[i][0] = '\0';
        g_in_len[i] = 0;
    }
    g_focus = 0;
    g_has_res = 0;
    g_res_ok = 0;
    g_solved_idx = -1;
    g_res_err[0] = '\0';
    g_res_line1[0] = '\0';
    g_res_line2[0] = '\0';
}

static void field_push(char ch)
{
    int idx = g_focus;
    int len = g_in_len[idx];
    if (len >= MAX_INPUT_LEN - 1) return;

    if (ch == '.') {
        for (int i = 0; i < len; i++) {
            if (g_in[idx][i] == '.' || g_in[idx][i] == 'E') return;
        }
        if (len == 0 || (len == 1 && g_in[idx][0] == '-')) {
            if (len + 2 >= MAX_INPUT_LEN) return;
            g_in[idx][len++] = '0';
        }
        g_in[idx][len++] = '.';
    } else if (ch == 'E') {
        for (int i = 0; i < len; i++) {
            if (g_in[idx][i] == 'E') return;
        }
        if (len == 0 || (len == 1 && g_in[idx][0] == '-')) {
            if (len + 2 >= MAX_INPUT_LEN) return;
            g_in[idx][len++] = '1';
        }
        g_in[idx][len++] = 'E';
    } else if (ch == '-') {
        if (len == 0) {
            g_in[idx][len++] = '-';
        } else if (g_in[idx][len - 1] == 'E') {
            g_in[idx][len++] = '-';
        } else if (g_in[idx][0] == '-') {
            for (int i = 0; i < len; i++) g_in[idx][i] = g_in[idx][i + 1];
            g_in_len[idx] = len - 1;
            return;
        } else if (len < MAX_INPUT_LEN - 1) {
            for (int i = len; i >= 0; i--) g_in[idx][i + 1] = g_in[idx][i];
            g_in[idx][0] = '-';
            g_in_len[idx] = len + 1;
            return;
        }
    } else {
        g_in[idx][len++] = ch;
    }
    g_in[idx][len] = '\0';
    g_in_len[idx] = len;
    g_has_res = 0;
}

static int key_to_digit(int key)
{
    switch (key) {
    case KEY_0: return '0';
    case KEY_1: return '1';
    case KEY_2: return '2';
    case KEY_3: return '3';
    case KEY_4: return '4';
    case KEY_5: return '5';
    case KEY_6: return '6';
    case KEY_7: return '7';
    case KEY_8: return '8';
    case KEY_9: return '9';
    default:    return 0;
    }
}

static int active_var_count(void)
{
    return (g_screen == SCREEN_ESCAPE) ? 2 : 3;
}

static void solve_active(void)
{
    g_has_res = 1;
    g_res_ok = 0;
    g_solved_idx = -1;
    g_res_line1[0] = '\0';
    g_res_line2[0] = '\0';

    if (g_screen == SCREEN_HUBBLE) {
        double ans = 0.0;
        int unk = -1;
        if (!ert_solve_hubble(g_in[0], g_in[1], g_in[2], &unk, &ans,
                              g_res_err, sizeof(g_res_err))) {
            return;
        }
        static const char * const syms[3]  = { "v", "d", "H0" };
        static const char * const units[3] = { "km/s", "Mly", "km/s/Mly" };
        format_double(ans, g_num1, sizeof(g_num1));
        set_str(g_res_line1, sizeof(g_res_line1), syms[unk]);
        cat_str(g_res_line1, sizeof(g_res_line1), " = ");
        cat_str(g_res_line1, sizeof(g_res_line1), g_num1);
        cat_str(g_res_line1, sizeof(g_res_line1), " ");
        cat_str(g_res_line1, sizeof(g_res_line1), units[unk]);
        g_solved_idx = unk;
        g_res_ok = 1;
    } else if (g_screen == SCREEN_ESCAPE) {
        double v_ms = 0.0, v_kms = 0.0;
        if (!ert_solve_escape(g_in[0], g_in[1], &v_ms, &v_kms,
                              g_res_err, sizeof(g_res_err))) {
            return;
        }
        format_double(v_ms, g_num1, sizeof(g_num1));
        format_double(v_kms, g_num2, sizeof(g_num2));
        set_str(g_res_line1, sizeof(g_res_line1), "v = ");
        cat_str(g_res_line1, sizeof(g_res_line1), g_num1);
        cat_str(g_res_line1, sizeof(g_res_line1), " m/s");
        set_str(g_res_line2, sizeof(g_res_line2), "v = ");
        cat_str(g_res_line2, sizeof(g_res_line2), g_num2);
        cat_str(g_res_line2, sizeof(g_res_line2), " km/s");
        g_res_ok = 1;
    } else if (g_screen == SCREEN_DENSITY) {
        double ans = 0.0;
        int unk = -1;
        if (!ert_solve_density(g_in[0], g_in[1], g_in[2], &unk, &ans,
                               g_res_err, sizeof(g_res_err))) {
            return;
        }
        static const char * const syms[3]  = { "D", "M", "V" };
        static const char * const units[3] = { "g/cm^3", "g", "cm^3" };
        format_double(ans, g_num1, sizeof(g_num1));
        set_str(g_res_line1, sizeof(g_res_line1), syms[unk]);
        cat_str(g_res_line1, sizeof(g_res_line1), " = ");
        cat_str(g_res_line1, sizeof(g_res_line1), g_num1);
        cat_str(g_res_line1, sizeof(g_res_line1), " ");
        cat_str(g_res_line1, sizeof(g_res_line1), units[unk]);
        g_solved_idx = unk;
        g_res_ok = 1;
    }
}

static void draw_menu(void)
{
    static const char * const tags[6] = { "[1]", "[2]", "[3]", "[4]", "[5]", "[6]" };
    static const char * const ar_titles[6] = {
        "قانون هابل (تباعد المجرات)",
        "سرعة الهروب (G = 6.67E-11)",
        "الكثافة (D = M / V)",
        "مرجع: مقياس موهس والظفر/المسمار",
        "مرجع: المدارات الأربعة والبراكين",
        "بطاقات التوصيل (16)"
    };
    static const char * const en_titles[6] = {
        "Hubble's Law (Recession)",
        "Escape Velocity (G=6.67E-11)",
        "Density (D = M / V)",
        "Ref: Mohs Scale & Nail Test",
        "Ref: Orbits & Volcanoes",
        "Matching Cards (16)"
    };
    static const char * const hints[6] = {
        "v = d * H0",
        "v = sqrt(2GM/R)",
        "D = M / V",
        "Mohs 1-10",
        "LEO/MEO/GEO",
        "16 Cards [F2]"
    };

    int ar = app_is_arabic();
    int dir = ar ? 2 : 1;

    r_clear();
    r_draw_header(ar ? "علوم الأرض والفضاء" : "Earth & Space Science", "ERTSOLV");

    for (int i = 0; i < 6; i++) {
        int y0 = 26 + i * 29;
        int y1 = y0 + 25;
        int sel = (i == g_menu_sel);

        r_draw_box(8, y0, SCREEN_W - 9, y1,
                   sel ? COL_SEL_GREEN : COL_CARD_BG,
                   sel ? COL_SEL_BORDER : COL_CARD_BORDER);

        r_draw_ascii(14, y0 + 4, tags[i], sel ? COL_GOLD : COL_CYAN);
        r_draw_ascii(40, y0 + 4, hints[i], sel ? COL_RES_TEXT : COL_TEXT_DIM);

        int hx = 40 + r_measure_ascii(hints[i]) + 6;
        const char *ttl = ar ? ar_titles[i] : en_titles[i];
        r_draw_text_box(hx, SCREEN_W - 14, y0 + 4,
                        ttl, strlen(ttl),
                        COL_TEXT, y0, y1, dir);
    }

    r_draw_fkeybar("", "Cards", "", "", "", "OPEN");
    dupdate();
}

static void draw_cards(void)
{
    const ErtCard *card = ert_cards_get(g_card_idx);
    int warm = app_is_warm_theme();

    dclear(warm ? WARM_BG : COL_BG);
    if (card && card->img) {
        dimage(6, 4, card->img);
    }

    if (warm) {
        /* Apply warm low-contrast sepia tone consistently across card pixels */
        uint16_t *vram = gint_vram;
        for (int y = 4; y < 220; y++) {
            uint16_t *row = &vram[y * DWIDTH];
            for (int x = 6; x < 390; x++) {
                uint16_t p = row[x];
                int r = (p >> 11) & 0x1F;
                int g = (p >> 5) & 0x3F;
                int b = p & 0x1F;
                int lum = r * 2 + g + b; /* 0..156 */
                uint16_t nr = (uint16_t)(3 + (lum * 6) / 156);
                uint16_t ng = (uint16_t)(5 + (lum * 12) / 156);
                uint16_t nb = (uint16_t)(2 + (lum * 5) / 156);
                row[x] = (uint16_t)((nr << 11) | (ng << 5) | nb);
            }
        }
    }

    dupdate();
}

static void draw_solver(void)
{
    int ar = app_is_arabic();
    int dir = ar ? 2 : 1;
    const char *title = "";
    const char *tag = "";
    const char *eq = "";
    const char *syms[3]   = { "", "", "" };
    const char *labels[3] = { "", "", "" };
    const char *units[3]  = { "", "", "" };
    int count = active_var_count();

    if (g_screen == SCREEN_HUBBLE) {
        title = ar ? "قانون هابل" : "Hubble's Law";
        tag = "HUBBLE";
        eq = "v = d * H0   (default H0 = 20.8)";
        syms[0] = "v";  labels[0] = ar ? "السرعة" : "Velocity";   units[0] = "km/s";
        syms[1] = "d";  labels[1] = ar ? "المسافة" : "Distance";  units[1] = "Mly";
        syms[2] = "H0"; labels[2] = ar ? "ثابت هابل" : "Hubble H0"; units[2] = "km/s/Mly";
    } else if (g_screen == SCREEN_ESCAPE) {
        title = ar ? "سرعة الهروب" : "Escape Velocity";
        tag = "ESCAPE";
        eq = "v = sqrt(2*G*M / R)   G=6.67E-11";
        syms[0] = "M"; labels[0] = ar ? "كتلة الجرم" : "Body Mass"; units[0] = "kg";
        syms[1] = "R"; labels[1] = ar ? "نصف القطر" : "Radius";    units[1] = "m";
    } else {
        title = ar ? "الكثافة" : "Density";
        tag = "DENSITY";
        eq = "D = M / V";
        syms[0] = "D"; labels[0] = ar ? "الكثافة" : "Density"; units[0] = "g/cm^3";
        syms[1] = "M"; labels[1] = ar ? "الكتلة" : "Mass";     units[1] = "g";
        syms[2] = "V"; labels[2] = ar ? "الحجم" : "Volume";    units[2] = "cm^3";
    }

    r_clear();
    r_draw_header(title, tag);

    /* Equation box */
    r_draw_box(8, EQ_TOP, SCREEN_W - 8, EQ_BOTTOM, COL_EQ_BG, COL_EQ_BORDER);
    int ew = r_measure_ascii(eq);
    int ex = (SCREEN_W - ew) / 2;
    if (ex < 12) ex = 12;
    r_draw_ascii(ex, EQ_TOP + 2, eq, COL_EQ_TEXT);

    /* Input rows */
    int y = 49;
    int row_h = (count == 2) ? 30 : 26;
    for (int i = 0; i < count; i++) {
        int active = (i == g_focus);
        int is_solved = (g_has_res && g_res_ok && g_solved_idx == i);

        r_draw_box(8, y, 224, y + row_h - 3,
                   active ? COL_INPUT_ACT : COL_INPUT_BG,
                   active ? COL_INPUT_FOCUS : (is_solved ? COL_SEL_BORDER : COL_INPUT_BORDER));

        int tx = r_draw_ascii(14, y + (row_h - 19) / 2, syms[i], active ? COL_GOLD : COL_CYAN);
        tx = r_draw_ascii(tx + 3, y + (row_h - 19) / 2, "=", COL_TEXT_DIM);

        const char *disp = g_in[i];
        uint16_t vcol = COL_TEXT;
        if (disp[0] == '\0') {
            if (g_screen == SCREEN_HUBBLE && i == 2 && !is_solved) {
                disp = "20.8 (def)";
                vcol = COL_GOLD;
            } else {
                disp = "?";
                vcol = active ? COL_GOLD : COL_TEXT_DIM;
            }
        }
        int cx = r_draw_ascii(tx + 6, y + (row_h - 19) / 2, disp, vcol);
        if (active && g_in[i][0] != '\0' && cx < 216) {
            drect(cx + 1, y + 4, cx + 2, y + row_h - 7, COL_GOLD);
        }

        /* Unit on middle-right, label on far right */
        r_draw_ascii(230, y + (row_h - 19) / 2, units[i], COL_TEXT_DIM);
        r_draw_text_box(294, SCREEN_W - 8, y + (row_h - 19) / 2,
                        labels[i], strlen(labels[i]),
                        active ? COL_TEXT : COL_TEXT_DIM, y, y + row_h, dir);
        y += row_h + 2;
    }

    /* Result box */
    int res_top = 138;
    if (!g_has_res) {
        r_draw_box(8, res_top, SCREEN_W - 8, RES_BOTTOM, COL_BG_BAR, COL_BORDER);
        const char *hint = ar
            ? "اترك مجهولاً واحداً (?) ثم اضغط EXE أو F6"
            : "Leave 1 field (?) blank, then press EXE or F6";
        r_draw_text_box(14, SCREEN_W - 14, res_top + 12,
                        hint, strlen(hint), COL_TEXT_DIM, res_top, RES_BOTTOM, dir);
        const char *kh = "F3/EXP: E   F2/(-): -   F1: Clr";
        int kw = r_measure_ascii(kh);
        r_draw_ascii((SCREEN_W - kw) / 2, res_top + 35, kh, COL_CYAN);
    } else if (!g_res_ok) {
        r_draw_box(8, res_top, SCREEN_W - 8, RES_BOTTOM, COL_ERR_BG, COL_ERR_BORDER);
        const char *emsg = ar ? g_res_err : "Check inputs / division by zero";
        r_draw_text_box(14, SCREEN_W - 14, res_top + 22,
                        emsg, strlen(emsg),
                        COL_ERR_TEXT, res_top, RES_BOTTOM, dir);
    } else {
        r_draw_box(8, res_top, SCREEN_W - 8, RES_BOTTOM, COL_RES_BG, COL_RES_BORDER);
        if (g_res_line2[0] != '\0') {
            int w1 = r_measure_ascii(g_res_line1);
            int w2 = r_measure_ascii(g_res_line2);
            r_draw_ascii((SCREEN_W - w1) / 2, res_top + 12, g_res_line1, COL_RES_TEXT);
            r_draw_ascii((SCREEN_W - w2) / 2, res_top + 34, g_res_line2, COL_GOLD);
        } else {
            int w1 = r_measure_ascii(g_res_line1);
            r_draw_ascii((SCREEN_W - w1) / 2, res_top + 22, g_res_line1, COL_RES_TEXT);
        }
    }

    r_draw_fkeybar("Clr", "(-)", "E", "", "Menu", "SOLVE");
    dupdate();
}

static void draw_ref(void)
{
    int ar = app_is_arabic();
    int dir = ar ? 2 : 1;
    const ErtRef *ref = ert_get_ref(g_ref_idx);
    int vis = MENU_ROWS_VIS;
    int max_scroll = ref->line_count - vis;
    if (max_scroll < 0) max_scroll = 0;
    if (g_ref_scroll > max_scroll) g_ref_scroll = max_scroll;
    if (g_ref_scroll < 0) g_ref_scroll = 0;

    r_clear();
    set_str(g_hdr_buf, sizeof(g_hdr_buf), ref->tag);
    cat_str(g_hdr_buf, sizeof(g_hdr_buf), " ");
    cat_int(g_hdr_buf, sizeof(g_hdr_buf), g_ref_scroll + 1);
    cat_str(g_hdr_buf, sizeof(g_hdr_buf), "/");
    cat_int(g_hdr_buf, sizeof(g_hdr_buf), ref->line_count);
    r_draw_header(ar ? ref->title_ar : ref->title_en, g_hdr_buf);

    const char * const *lines = ar ? ref->lines : ref->lines_en;
    for (int r = 0; r < vis; r++) {
        int idx = g_ref_scroll + r;
        if (idx >= ref->line_count) break;
        const char *line = lines[idx];
        int y = MENU_TOP + r * MENU_ROW_H + 1;
        if (line[0] == '#') {
            drect(6, y, SCREEN_W - 7, y + 16, COL_HDR_BG);
            drect(6, y + 16, SCREEN_W - 7, y + 16, COL_HDR_BORDER);
            const char *txt = (line[1] == ' ') ? (line + 2) : (line + 1);
            r_draw_text_box(12, SCREEN_W - 12, y, txt, strlen(txt),
                            COL_GOLD, MENU_TOP, MENU_BOTTOM, dir);
        } else {
            r_draw_text_box(10, SCREEN_W - 10, y, line, strlen(line),
                            COL_TEXT, MENU_TOP, MENU_BOTTOM, dir);
        }
    }

    r_draw_fkeybar("PgUp", "PgDn", "Mohs", "Orbits", "Menu", "");
    dupdate();
}

static void handle_solver_key(int k)
{
    int count = active_var_count();
    if (k == KEY_EXIT || k == KEY_F5) {
        g_screen = SCREEN_MENU;
        return;
    }
    if (k == KEY_F1) {
        clear_fields();
        return;
    }
    if (k == KEY_F6 || k == KEY_EXE) {
        solve_active();
        return;
    }
    if (k == KEY_UP) {
        g_focus = (g_focus + count - 1) % count;
        return;
    }
    if (k == KEY_DOWN) {
        g_focus = (g_focus + 1) % count;
        return;
    }
    if (k == KEY_ACON) {
        g_in[g_focus][0] = '\0';
        g_in_len[g_focus] = 0;
        g_has_res = 0;
        return;
    }
    if (k == KEY_DEL) {
        if (g_in_len[g_focus] > 0) {
            g_in_len[g_focus]--;
            g_in[g_focus][g_in_len[g_focus]] = '\0';
            g_has_res = 0;
        }
        return;
    }
    int d = key_to_digit(k);
    if (d) {
        field_push((char)d);
        return;
    }
    if (k == KEY_DOT) {
        field_push('.');
        return;
    }
    if (k == KEY_F2 || k == KEY_NEG || k == KEY_SUB) {
        field_push('-');
        return;
    }
    if (k == KEY_F3 || k == KEY_EXP) {
        field_push('E');
        return;
    }
}

static void open_menu_item(int idx)
{
    if (idx == 0) { clear_fields(); g_screen = SCREEN_HUBBLE; }
    else if (idx == 1) { clear_fields(); g_screen = SCREEN_ESCAPE; }
    else if (idx == 2) { clear_fields(); g_screen = SCREEN_DENSITY; }
    else if (idx == 3) { g_ref_idx = 0; g_ref_scroll = 0; g_screen = SCREEN_REF; }
    else if (idx == 4) { g_ref_idx = 1; g_ref_scroll = 0; g_screen = SCREEN_REF; }
    else if (idx == 5) { g_card_idx = 0; g_screen = SCREEN_CARDS; }
}

int main(void)
{
    for (;;) {
        if (!calc_launcher_run()) return 0;
        app_clear_reset();
        g_screen = SCREEN_MENU;
        g_menu_sel = 0;
        clear_fields();

        for (;;) {
            if (g_screen == SCREEN_MENU) draw_menu();
            else if (g_screen == SCREEN_REF) draw_ref();
            else if (g_screen == SCREEN_CARDS) draw_cards();
            else draw_solver();

            key_event_t ev;
            int grc = app_getkey(&ev);
            if (grc < 0) break;
            if (grc == 0) continue;
            int k = ev.key;

            if (g_screen == SCREEN_MENU) {
                if (k == KEY_EXIT) break;
                else if (k == KEY_UP) g_menu_sel = (g_menu_sel + 5) % 6;
                else if (k == KEY_DOWN) g_menu_sel = (g_menu_sel + 1) % 6;
                else if (k == KEY_1) { g_menu_sel = 0; open_menu_item(0); }
                else if (k == KEY_2) { g_menu_sel = 1; open_menu_item(1); }
                else if (k == KEY_3) { g_menu_sel = 2; open_menu_item(2); }
                else if (k == KEY_4) { g_menu_sel = 3; open_menu_item(3); }
                else if (k == KEY_5) { g_menu_sel = 4; open_menu_item(4); }
                else if (k == KEY_6 || k == KEY_F2) { g_menu_sel = 5; open_menu_item(5); }
                else if (k == KEY_EXE || k == KEY_F6) open_menu_item(g_menu_sel);
            } else if (g_screen == SCREEN_CARDS) {
                if (k == KEY_EXIT || k == KEY_F5) {
                    g_screen = SCREEN_MENU;
                } else if (k == KEY_LEFT || k == KEY_F1) {
                    g_card_idx = (g_card_idx + ERT_CARD_COUNT - 1) % ERT_CARD_COUNT;
                } else if (k == KEY_RIGHT || k == KEY_F2) {
                    g_card_idx = (g_card_idx + 1) % ERT_CARD_COUNT;
                } else if (k == KEY_UP) {
                    g_card_idx = (g_card_idx + ERT_CARD_COUNT - 3) % ERT_CARD_COUNT;
                } else if (k == KEY_DOWN) {
                    g_card_idx = (g_card_idx + 3) % ERT_CARD_COUNT;
                }
            } else if (g_screen == SCREEN_REF) {
                if (k == KEY_EXIT || k == KEY_F5) g_screen = SCREEN_MENU;
                else if (k == KEY_UP) { if (g_ref_scroll > 0) g_ref_scroll--; }
                else if (k == KEY_DOWN) g_ref_scroll++;
                else if (k == KEY_F1) {
                    g_ref_scroll -= (MENU_ROWS_VIS - 1);
                    if (g_ref_scroll < 0) g_ref_scroll = 0;
                } else if (k == KEY_F2) {
                    g_ref_scroll += (MENU_ROWS_VIS - 1);
                } else if (k == KEY_F3 || k == KEY_LEFT) {
                    g_ref_idx = 0; g_ref_scroll = 0;
                } else if (k == KEY_F4 || k == KEY_RIGHT) {
                    g_ref_idx = 1; g_ref_scroll = 0;
                }
            } else {
                handle_solver_key(k);
            }
        }
    }
}
