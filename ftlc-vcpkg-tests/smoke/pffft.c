#if __has_include(<pffft/pffft.h>)
#include <pffft/pffft.h>
#else
#include <pffft.h>
#endif
#include <math.h>
#include "check.h"
int main(void) { enum { N = 256 }; PFFFT_Setup* s = pffft_new_setup(N, PFFFT_REAL); CHECK(s); float *a = pffft_aligned_malloc(N * 4), *b = pffft_aligned_malloc(N * 4), *c = pffft_aligned_malloc(N * 4), *w = pffft_aligned_malloc(N * 4); for (int i = 0; i < N; i++) a[i] = cosf(2 * 3.14159265f * 5 * i / N); pffft_transform_ordered(s, a, b, w, PFFFT_FORWARD); CHECK(fabsf(b[10] - 128) < .01f); pffft_transform_ordered(s, b, c, w, PFFFT_BACKWARD); for (int i = 0; i < N; i++) CHECK(fabsf(c[i] / N - a[i]) < 1e-5f); puts("ok"); }
