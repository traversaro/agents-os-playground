#include <zlib-ng.h>
#include "check.h"
int main(void) { size_t n = 200000, k, m; unsigned char *a = malloc(n), *c = malloc(n * 2), *d = malloc(n); fill(a, n); for (int l = 0; l <= 9; l += 3) { k = n * 2; m = n; CHECK(zng_compress2(c, &k, a, n, l) == Z_OK && zng_uncompress(d, &m, c, k) == Z_OK && m == n && !memcmp(a, d, n)); printf("%d ok\n", l); } printf("%08x %08x\n", zng_crc32(0, a, n), zng_adler32(1, a, n)); }
