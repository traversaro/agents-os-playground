// without: kissfft-(double|int)
#if __has_include(<kissfft/kiss_fft.h>)
#include <kissfft/kiss_fft.h>
#else
#include <kiss_fft.h>
#endif
#include <math.h>
#include "check.h"
int main(void) { int z[] = {16, 60, 77}; for (int k = 0; k < 3; k++) { int n = z[k]; kiss_fft_cfg f = kiss_fft_alloc(n, 0, 0, 0), g = kiss_fft_alloc(n, 1, 0, 0); kiss_fft_cpx a[100], b[100], c[100]; for (int i = 0; i < n; i++) { a[i].r = i % 7; a[i].i = i % 3; } kiss_fft(f, a, b); kiss_fft(g, b, c); for (int i = 0; i < n; i++) CHECK(fabs(c[i].r / n - a[i].r) < 1e-4 && fabs(c[i].i / n - a[i].i) < 1e-4); printf("%d %.2f\n", n, b[0].r); } }
