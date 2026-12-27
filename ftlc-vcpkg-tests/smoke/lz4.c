#include <lz4.h>
#include <lz4hc.h>
#include <lz4frame.h>
#include "check.h"
int main(void) { int n = 200000, b = LZ4_compressBound(n); char *a = malloc(n), *c = malloc(b + 1000), *d = malloc(n); fill((unsigned char*)a, n);
  int k = LZ4_compress_default(a, c, n, b); CHECK(k > 0 && LZ4_decompress_safe(c, d, k, n) == n && !memcmp(a, d, n)); printf("%d %08x\n", k, fnv(c, k));
  k = LZ4_compress_HC(a, c, n, b, 9); CHECK(k > 0 && LZ4_decompress_safe(c, d, k, n) == n && !memcmp(a, d, n)); printf("%d %08x\n", k, fnv(c, k)); CHECK(LZ4_decompress_safe(c, d, k - 3, n) < 0);
  size_t f = LZ4F_compressFrame(c, b + 1000, a, n, NULL); CHECK(!LZ4F_isError(f)); LZ4F_dctx* x; LZ4F_createDecompressionContext(&x, LZ4F_VERSION); size_t o = n, i = f; memset(d, 0, n); CHECK(LZ4F_decompress(x, d, &o, c, &i, NULL) == 0 && o == (size_t)n && !memcmp(a, d, n)); printf("frame %zu\n", f); }
