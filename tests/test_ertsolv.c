#include "earth_solver.h"
#include "numfmt.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static int g_pass = 0;
static int g_fail = 0;
static char g_buf[32];
static char g_err[96];

static void check_near(const char *name, double got, double exp_v, double tol)
{
    if (isfinite(got) && fabs(got - exp_v) <= tol) g_pass++;
    else {
        g_fail++;
        printf("FAIL [%s]: got %.10g, expected %.10g\n", name, got, exp_v);
    }
}

static void check_str(const char *name, const char *got, const char *exp_s)
{
    if (strcmp(got, exp_s) == 0) g_pass++;
    else {
        g_fail++;
        printf("FAIL [%s]: got '%s', expected '%s'\n", name, got, exp_s);
    }
}

static void check_true(const char *name, int cond)
{
    if (cond) g_pass++;
    else {
        g_fail++;
        printf("FAIL [%s]\n", name);
    }
}

int main(void)
{
    int unk = -1;
    double ans = 0.0, v_ms = 0.0, v_kms = 0.0;

    /* 1. Hubble: d=23, H0=20.8 -> v=478.4 km/s */
    check_true("hubble v ok", ert_solve_hubble("", "23", "20.8", &unk, &ans, g_err, sizeof(g_err)));
    check_true("hubble v idx", unk == 0);
    check_near("hubble v num", ans, 478.4, 1e-6);
    format_double(ans, g_buf, sizeof(g_buf));
    check_str("hubble v fmt", g_buf, "478.4");

    /* Hubble default H0=20.8 when blank */
    check_true("hubble def ok", ert_solve_hubble("", "23", "", &unk, &ans, g_err, sizeof(g_err)));
    format_double(ans, g_buf, sizeof(g_buf));
    check_str("hubble def fmt", g_buf, "478.4");

    /* Hubble reverse: d and H0 */
    check_true("hubble d ok", ert_solve_hubble("478.4", "", "", &unk, &ans, g_err, sizeof(g_err)));
    check_true("hubble d idx", unk == 1);
    check_near("hubble d num", ans, 23.0, 1e-6);
    format_double(ans, g_buf, sizeof(g_buf));
    check_str("hubble d fmt", g_buf, "23");

    check_true("hubble H0 ok", ert_solve_hubble("478.4", "23", "", &unk, &ans, g_err, sizeof(g_err)));
    check_true("hubble H0 idx", unk == 2);
    check_near("hubble H0 num", ans, 20.8, 1e-6);
    format_double(ans, g_buf, sizeof(g_buf));
    check_str("hubble H0 fmt", g_buf, "20.8");

    /* Hubble guards */
    check_true("hubble d=0 guard", !ert_solve_hubble("100", "0", "", &unk, &ans, g_err, sizeof(g_err)));
    check_true("hubble H0=0 guard", !ert_solve_hubble("100", "", "0", &unk, &ans, g_err, sizeof(g_err)));
    check_true("hubble all-full guard", !ert_solve_hubble("10", "1", "10", &unk, &ans, g_err, sizeof(g_err)));

    /* 2. Escape velocity (Moon): M=7.35e22, R=1.5e6 -> 2556.68 m/s (2.5567 km/s) */
    check_true("escape ok", ert_solve_escape("7.35E22", "1.5E6", &v_ms, &v_kms, g_err, sizeof(g_err)));
    check_near("escape m/s num", v_ms, 2556.67753, 1e-3);
    check_near("escape km/s num", v_kms, 2.55667753, 1e-5);
    format_double(v_ms, g_buf, sizeof(g_buf));
    check_str("escape m/s fmt", g_buf, "2556.68");
    format_double(v_kms, g_buf, sizeof(g_buf));
    check_str("escape km/s fmt", g_buf, "2.55668");

    /* Escape guards */
    check_true("escape R=0 guard", !ert_solve_escape("7.35E22", "0", &v_ms, &v_kms, g_err, sizeof(g_err)));
    check_true("escape neg M guard", !ert_solve_escape("-5", "100", &v_ms, &v_kms, g_err, sizeof(g_err)));

    /* 3. Density (Gold): M=5, D=19.3 -> V=0.2591 cm^3 */
    check_true("density V ok", ert_solve_density("19.3", "5", "", &unk, &ans, g_err, sizeof(g_err)));
    check_true("density V idx", unk == 2);
    check_near("density V num", ans, 0.2590673575, 1e-6);
    format_double(ans, g_buf, sizeof(g_buf));
    check_str("density V fmt", g_buf, "0.259067");

    check_true("density D ok", ert_solve_density("", "5", "0.2590673575", &unk, &ans, g_err, sizeof(g_err)));
    check_true("density D idx", unk == 0);
    check_near("density D num", ans, 19.3, 1e-4);

    check_true("density M ok", ert_solve_density("19.3", "", "0.2590673575", &unk, &ans, g_err, sizeof(g_err)));
    check_true("density M idx", unk == 1);
    check_near("density M num", ans, 5.0, 1e-4);

    /* Density guards */
    check_true("density V=0 guard", !ert_solve_density("", "5", "0", &unk, &ans, g_err, sizeof(g_err)));
    check_true("density D=0 guard", !ert_solve_density("0", "5", "", &unk, &ans, g_err, sizeof(g_err)));
    check_true("density 2-empty guard", !ert_solve_density("", "", "5", &unk, &ans, g_err, sizeof(g_err)));

    printf("test_ertsolv summary: %d passed, %d failed\n", g_pass, g_fail);
    return (g_fail == 0) ? 0 : 1;
}
