#if __has_include(<liblzf/lzf.h>)
#include <liblzf/lzf.h>
#else
#include <lzf.h>
#endif
#include "check.h"
int main(void) { unsigned n = 50000; unsigned char *a = malloc(n), *c = malloc(n), *d = malloc(n); fill(a, n); unsigned k = lzf_compress(a, n, c, n - 1); CHECK(k && lzf_decompress(c, k, d, n) == n && !memcmp(a, d, n)); printf("%u\n", k); }
