#include <libbase64.h>
#include "check.h"
int main(void) { static unsigned char a[5000]; fill(a, sizeof a); static char e[8000]; static char d[6000]; size_t n, m; for (int k = 0; k < 5000; k += 613) { base64_encode((char*)a, k, e, &n, 0); CHECK(n == (size_t)(k + 2) / 3 * 4); CHECK(base64_decode(e, n, d, &m, 0) == 1 && m == (size_t)k && !memcmp(a, d, k)); } printf("%08x\n", fnv(e, n)); e[7] = '*'; CHECK(base64_decode(e, n, d, &m, 0) == 0); }
