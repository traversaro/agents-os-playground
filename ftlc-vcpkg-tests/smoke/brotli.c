#include <brotli/encode.h>
#include <brotli/decode.h>
#include "check.h"
int main(void) { size_t n = 200000; unsigned char *a = malloc(n), *c = malloc(n * 2), *d = malloc(n); fill(a, n); for (int q = 0; q <= 11; q++) { size_t k = n * 2, m = n; CHECK(BrotliEncoderCompress(q, 22, BROTLI_MODE_GENERIC, n, a, &k, c)); memset(d, 0, n); CHECK(BrotliDecoderDecompress(k, c, &m, d) == BROTLI_DECODER_RESULT_SUCCESS && m == n && !memcmp(a, d, n)); printf("%d %zu %08x\n", q, k, fnv(c, k)); m = n; CHECK(BrotliDecoderDecompress(k - 9, c, &m, d) != BROTLI_DECODER_RESULT_SUCCESS); } }
