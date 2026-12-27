// flags: -lm
#include <fftw3.h>
#include <math.h>
#include "check.h"
int main(void) { int s[] = {16, 60, 97, 1024}; for (int k = 0; k < 4; k++) { int n = s[k]; fftw_complex *a = fftw_alloc_complex(n), *b = fftw_alloc_complex(n), *c = fftw_alloc_complex(n); fftw_plan f = fftw_plan_dft_1d(n, a, b, FFTW_FORWARD, FFTW_ESTIMATE), g = fftw_plan_dft_1d(n, b, c, FFTW_BACKWARD, FFTW_ESTIMATE); for (int i = 0; i < n; i++) { a[i][0] = sin(i * .3) + i % 5; a[i][1] = cos(i * .7); } fftw_execute(f); double re = 0; for (int i = 0; i < n; i++) re += a[i][0]; CHECK(fabs(re - b[0][0]) < 1e-9 * n); fftw_execute(g); for (int i = 0; i < n; i++) CHECK(fabs(c[i][0] / n - a[i][0]) < 1e-10 && fabs(c[i][1] / n - a[i][1]) < 1e-10); printf("%d %.6f %.6f\n", n, b[1][0], b[1][1]); } }
