#include <cminpack-1/cminpack.h>
#include <math.h>
#include "check.h"
static int f(void* p, int m, int n, const double* x, double* r, int fl) { for (int i = 0; i < m; i++) { double t = i * .1; r[i] = 3 * exp(-1.5 * t) + .7 - (x[0] * exp(-x[1] * t) + x[2]); } return 0; }
int main(void) { double x[3] = {1, 1, 0}, r[40], w[400]; int iw[3]; int i = lmdif1(f, 0, 40, 3, x, r, 1e-12, iw, w, 400); CHECK(i >= 1 && i <= 4); CHECK(fabs(x[0] - 3) < 1e-6 && fabs(x[1] - 1.5) < 1e-6 && fabs(x[2] - .7) < 1e-6); printf("%.5f %.5f %.5f\n", x[0], x[1], x[2]); }
