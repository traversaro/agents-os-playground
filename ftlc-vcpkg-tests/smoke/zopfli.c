#if __has_include(<zopfli/zopfli.h>)
#include <zopfli/zopfli.h>
#else
#include <zopfli.h>
#endif
#include "check.h"
int main(void) { ZopfliOptions o; ZopfliInitOptions(&o); o.numiterations = 3; static unsigned char a[20000]; fill(a, sizeof a); unsigned char* c = 0; size_t n = 0; ZopfliCompress(&o, ZOPFLI_FORMAT_GZIP, a, sizeof a, &c, &n); CHECK(n > 100 && c[0] == 0x1f && c[1] == 0x8b); printf("%zu %08x\n", n, fnv(c, n)); }
