#include <libbz3.h>
#include "check.h"
int main(void) { size_t n = 100000, k = bz3_bound(n), m = n; unsigned char *a = malloc(n), *c = malloc(k), *d = malloc(n + 100); fill(a, n); CHECK(bz3_compress(1 << 20, a, c, n, &k) == BZ3_OK); CHECK(bz3_decompress(c, d, k, &m) == BZ3_OK && m == n && !memcmp(a, d, n)); printf("%zu %08x\n", k, fnv(c, k)); }
