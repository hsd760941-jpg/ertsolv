#include "earth_solver.h"
#include "numfmt.h"
#include <math.h>
#include <string.h>

static void set_err(char *err_ar, int err_sz, const char *msg)
{
    if (!err_ar || err_sz <= 0 || !msg) return;
    int i = 0;
    while (msg[i] != '\0' && i + 1 < err_sz) {
        err_ar[i] = msg[i];
        i++;
    }
    err_ar[i] = '\0';
}

static int is_blank(const char *s)
{
    if (!s) return 1;
    while (*s == ' ') s++;
    return *s == '\0';
}

int ert_solve_hubble(const char *s_v, const char *s_d, const char *s_h0,
                     int *solved_idx, double *ans_out, char *err_ar, int err_sz)
{
    int bv = is_blank(s_v);
    int bd = is_blank(s_d);
    int bh = is_blank(s_h0);

    double v = 0.0, d = 0.0, h0 = ERT_H0_DEFAULT;

    if (!bv && !parse_double(s_v, &v)) {
        set_err(err_ar, err_sz, "قيمة غير صالحة للسرعة v");
        return 0;
    }
    if (!bd && !parse_double(s_d, &d)) {
        set_err(err_ar, err_sz, "قيمة غير صالحة للمسافة d");
        return 0;
    }
    if (!bh && !parse_double(s_h0, &h0)) {
        set_err(err_ar, err_sz, "قيمة غير صالحة للثابت H0");
        return 0;
    }

    int unk = -1;
    double ans = 0.0;

    if (bv && !bd) {
        /* Solve v = d * H0 (H0 defaults to 20.8 if blank) */
        unk = 0;
        ans = d * (bh ? ERT_H0_DEFAULT : h0);
    } else if (!bv && bd) {
        /* Solve d = v / H0 (H0 defaults to 20.8 if blank) */
        double denom = bh ? ERT_H0_DEFAULT : h0;
        if (fabs(denom) < 1e-12) {
            set_err(err_ar, err_sz, "خطأ رياضي: القسمة على صفر");
            return 0;
        }
        unk = 1;
        ans = v / denom;
    } else if (!bv && !bd && bh) {
        /* Solve H0 = v / d */
        if (fabs(d) < 1e-12) {
            set_err(err_ar, err_sz, "خطأ رياضي: القسمة على صفر");
            return 0;
        }
        unk = 2;
        ans = v / d;
    } else {
        set_err(err_ar, err_sz, "اترك متغيراً واحداً (?) للحساب");
        return 0;
    }

    if (!isfinite(ans)) {
        set_err(err_ar, err_sz, "خطأ رياضي");
        return 0;
    }
    if (solved_idx) *solved_idx = unk;
    if (ans_out) *ans_out = ans;
    return 1;
}

int ert_solve_escape(const char *s_m, const char *s_r,
                     double *v_ms_out, double *v_kms_out, char *err_ar, int err_sz)
{
    double m = 0.0, r = 0.0;
    if (is_blank(s_m) || !parse_double(s_m, &m)) {
        set_err(err_ar, err_sz, "أدخل قيمة صحيحة للكتلة M");
        return 0;
    }
    if (is_blank(s_r) || !parse_double(s_r, &r)) {
        set_err(err_ar, err_sz, "أدخل قيمة صحيحة لنصف القطر R");
        return 0;
    }
    if (m < 0.0 || r <= 0.0) {
        set_err(err_ar, err_sz, "خطأ رياضي: M>=0 و R>0");
        return 0;
    }

    double v_ms = sqrt((2.0 * ERT_G * m) / r);
    double v_kms = v_ms / 1000.0;
    if (!isfinite(v_ms) || !isfinite(v_kms)) {
        set_err(err_ar, err_sz, "خطأ رياضي");
        return 0;
    }
    if (v_ms_out) *v_ms_out = v_ms;
    if (v_kms_out) *v_kms_out = v_kms;
    return 1;
}

int ert_solve_density(const char *s_d, const char *s_m, const char *s_v,
                      int *solved_idx, double *ans_out, char *err_ar, int err_sz)
{
    int bd = is_blank(s_d);
    int bm = is_blank(s_m);
    int bv = is_blank(s_v);

    int empty_cnt = bd + bm + bv;
    if (empty_cnt != 1) {
        set_err(err_ar, err_sz, "اترك متغيراً واحداً (?) للحساب");
        return 0;
    }

    double d = 0.0, m = 0.0, v = 0.0;
    if (!bd && !parse_double(s_d, &d)) {
        set_err(err_ar, err_sz, "قيمة غير صالحة للكثافة D");
        return 0;
    }
    if (!bm && !parse_double(s_m, &m)) {
        set_err(err_ar, err_sz, "قيمة غير صالحة للكتلة M");
        return 0;
    }
    if (!bv && !parse_double(s_v, &v)) {
        set_err(err_ar, err_sz, "قيمة غير صالحة للحجم V");
        return 0;
    }

    int unk = -1;
    double ans = 0.0;
    if (bd) {
        if (fabs(v) < 1e-12) {
            set_err(err_ar, err_sz, "خطأ رياضي: القسمة على صفر");
            return 0;
        }
        unk = 0;
        ans = m / v;
    } else if (bm) {
        unk = 1;
        ans = d * v;
    } else {
        if (fabs(d) < 1e-12) {
            set_err(err_ar, err_sz, "خطأ رياضي: القسمة على صفر");
            return 0;
        }
        unk = 2;
        ans = m / d;
    }

    if (!isfinite(ans)) {
        set_err(err_ar, err_sz, "خطأ رياضي");
        return 0;
    }
    if (solved_idx) *solved_idx = unk;
    if (ans_out) *ans_out = ans;
    return 1;
}
