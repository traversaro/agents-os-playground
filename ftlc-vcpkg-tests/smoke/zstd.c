#include <zstd.h>
#include "check.h"
int main(void) {
  size_t n = 300000; unsigned char *a = malloc(n), *c = malloc(ZSTD_compressBound(n)), *d = malloc(n); fill(a, n);
  int lv[] = {-3, 1, 3, 9, 19}; for (int i = 0; i < 5; i++) { size_t k = ZSTD_compress(c, ZSTD_compressBound(n), a, n, lv[i]); CHECK(!ZSTD_isError(k)); memset(d, 0, n);
    CHECK(ZSTD_decompress(d, n, c, k) == n && !memcmp(a, d, n)); printf("%d %zu %08x\n", lv[i], k, fnv(c, k)); CHECK(ZSTD_isError(ZSTD_decompress(d, n, c, k - 5))); }
  ZSTD_CCtx* x = ZSTD_createCCtx(); ZSTD_CCtx_setParameter(x, ZSTD_c_checksumFlag, 1); size_t k = ZSTD_compress2(x, c, ZSTD_compressBound(n), a, n); CHECK(!ZSTD_isError(k)); c[k - 1] ^= 1; CHECK(ZSTD_isError(ZSTD_decompress(d, n, c, k))); }
