#include <fastlz.h>
#include "check.h"
int main(void) { int n = 60000; unsigned char *a = malloc(n), *c = malloc(n * 2), *d = malloc(n); fill(a, n); for (int l = 1; l <= 2; l++) { int k = fastlz_compress_level(l, a, n, c); CHECK(k > 0 && fastlz_decompress(c, k, d, n) == n && !memcmp(a, d, n)); printf("%d %d %08x\n", l, k, fnv(c, k)); } }
