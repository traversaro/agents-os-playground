#include <gsl/gsl_sf_bessel.h>
#include <gsl/gsl_integration.h>
#include <gsl/gsl_linalg.h>
#include <gsl/gsl_rng.h>
#include <gsl/gsl_multimin.h>
#include <math.h>
#include "check.h"
static double f(double x, void* p) { return log(x) / sqrt(x); }
int main(void) { double j = gsl_sf_bessel_J0(5); CHECK(fabs(j + 1.775967713143382642e-01) < 1e-15); gsl_integration_workspace* w = gsl_integration_workspace_alloc(1000); gsl_function F = {f, 0}; double r, e; CHECK(!gsl_integration_qags(&F, 0, 1, 0, 1e-7, 1000, w, &r, &e) && fabs(r + 4) < 1e-9); double a[] = {.18, .6, .57, .96, .41, .24, .99, .58, .14, .3, .97, .66, .51, .13, .19, .85}, b[] = {1, 2, 3, 4}, c[16]; memcpy(c, a, sizeof a); gsl_matrix_view m = gsl_matrix_view_array(a, 4, 4); gsl_vector_view v = gsl_vector_view_array(b, 4); gsl_vector* x = gsl_vector_alloc(4); gsl_permutation* p = gsl_permutation_alloc(4); int s; gsl_linalg_LU_decomp(&m.matrix, p, &s); gsl_linalg_LU_solve(&m.matrix, p, &v.vector, x); for (int i = 0; i < 4; i++) { double t = 0; for (int k = 0; k < 4; k++) t += c[4 * i + k] * gsl_vector_get(x, k); CHECK(fabs(t - b[i]) < 1e-11); } gsl_rng* g = gsl_rng_alloc(gsl_rng_mt19937); gsl_rng_set(g, 4357); unsigned long u = 0; for (int i = 0; i < 1000; i++) u = gsl_rng_get(g); CHECK(u == 1186927261); printf("%.12f %lu\n", j, u); }
