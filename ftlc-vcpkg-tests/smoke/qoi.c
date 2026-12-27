#define QOI_IMPLEMENTATION
#include <qoi.h>
#include "check.h"
int main(void) { static unsigned char a[64 * 64 * 4]; fill(a, sizeof a); qoi_desc d = {64, 64, 4, QOI_SRGB}, e; int n; void* q = qoi_encode(a, &d, &n); CHECK(q); void* r = qoi_decode(q, n, &e, 4); CHECK(r && e.width == 64 && !memcmp(a, r, sizeof a)); printf("%d %08x\n", n, fnv(q, n)); }
