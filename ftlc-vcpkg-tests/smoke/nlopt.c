#include <nlopt.h>
#include <math.h>
#include "check.h"
static double f(unsigned n, const double* x, double* g, void* d) { if (g) { g[0] = -2 * (1 - x[0]) - 400 * x[0] * (x[1] - x[0] * x[0]); g[1] = 200 * (x[1] - x[0] * x[0]); } return (1 - x[0]) * (1 - x[0]) + 100 * (x[1] - x[0] * x[0]) * (x[1] - x[0] * x[0]); }
int main(void) { nlopt_algorithm a[] = {NLOPT_LN_SBPLX, NLOPT_LN_NELDERMEAD, NLOPT_LD_MMA, NLOPT_LN_BOBYQA}; for (int i = 0; i < 4; i++) { nlopt_opt o = nlopt_create(a[i], 2); nlopt_set_min_objective(o, f, 0); nlopt_set_xtol_rel(o, 1e-10); nlopt_set_maxeval(o, 20000); double x[2] = {-1.2, 1}, v; CHECK(nlopt_optimize(o, x, &v) > 0); printf("%s %.3f %.3f\n", nlopt_algorithm_name(a[i]), x[0], x[1]); nlopt_destroy(o); } }
