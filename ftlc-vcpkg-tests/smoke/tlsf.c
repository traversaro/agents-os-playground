#include <tlsf.h>
#include "check.h"
int main(void) { static long long mem[1 << 15]; tlsf_t t = tlsf_create_with_pool(mem, sizeof mem); CHECK(t); void* p[300] = {0}; unsigned s = 7; for (int i = 0; i < 20000; i++) { s = s * 1103515245 + 12345; int k = (s >> 16) % 300; if (p[k]) { CHECK(*(int*)p[k] == k); tlsf_free(t, p[k]); p[k] = 0; } else { p[k] = tlsf_malloc(t, 8 + (s >> 8) % 500); if (p[k]) *(int*)p[k] = k; } } CHECK(!tlsf_check(t)); puts("ok"); }
