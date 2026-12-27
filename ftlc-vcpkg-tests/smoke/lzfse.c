#include <lzfse.h>
#include "check.h"
int main(void) { size_t n = 100000; unsigned char *a = malloc(n), *c = malloc(n), *d = malloc(n + 1); fill(a, n); size_t k = lzfse_encode_buffer(c, n, a, n, 0); CHECK(k && lzfse_decode_buffer(d, n + 1, c, k, 0) == n && !memcmp(a, d, n)); printf("%zu %08x\n", k, fnv(c, k)); }
