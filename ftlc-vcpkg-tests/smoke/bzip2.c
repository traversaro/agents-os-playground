#include <bzlib.h>
#include "check.h"
int main(void) { unsigned n = 200000; char *a = malloc(n), *c = malloc(n * 2), *d = malloc(n); fill((unsigned char*)a, n);
  for (int l = 1; l <= 9; l += 4) { unsigned k = n * 2, m = n; CHECK(BZ2_bzBuffToBuffCompress(c, &k, a, n, l, 0, 30) == BZ_OK); CHECK(BZ2_bzBuffToBuffDecompress(d, &m, c, k, 0, 0) == BZ_OK && m == n && !memcmp(a, d, n)); printf("%d %u %08x\n", l, k, fnv(c, k)); }
  unsigned k = n * 2, m = n; BZ2_bzBuffToBuffCompress(c, &k, a, n, 9, 0, 30); c[k / 2] ^= 4; CHECK(BZ2_bzBuffToBuffDecompress(d, &m, c, k, 0, 0) != BZ_OK); }
