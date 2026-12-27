#ifndef ERTSOLV_EARTH_SOLVER_H
#define ERTSOLV_EARTH_SOLVER_H

#define ERT_G          6.67e-11
#define ERT_H0_DEFAULT 20.8

/* 1) Hubble's Law: v = d * H0 (default H0 = 20.8 if blank when solving v or d).
      solved_idx: 0 = v (km/s), 1 = d (Mly), 2 = H0 (km/s/Mly).
      Returns 1 on success, 0 on error (err_ar filled if non-NULL). */
int ert_solve_hubble(const char *s_v, const char *s_d, const char *s_h0,
                     int *solved_idx, double *ans_out, char *err_ar, int err_sz);

/* 2) Escape Velocity: v = sqrt(2 * G * M / R).
      Outputs BOTH v (m/s) and v (km/s). Returns 1 on success, 0 on error. */
int ert_solve_escape(const char *s_m, const char *s_r,
                     double *v_ms_out, double *v_kms_out, char *err_ar, int err_sz);

/* 3) Density: D = M / V.
      solved_idx: 0 = D (g/cm^3), 1 = M (g), 2 = V (cm^3).
      Returns 1 on success, 0 on error. */
int ert_solve_density(const char *s_d, const char *s_m, const char *s_v,
                      int *solved_idx, double *ans_out, char *err_ar, int err_sz);

#endif /* ERTSOLV_EARTH_SOLVER_H */
