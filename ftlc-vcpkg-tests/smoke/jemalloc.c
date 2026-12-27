#include <jemalloc/jemalloc.h>
#include "check.h"
int main(void) { void* p[500] = {0}; unsigned s = 7; for (int i = 0; i < 50000; i++) { s = s * 1103515245 + 12345; int k = (s >> 16) % 500; if (p[k]) { CHECK(*(int*)p[k] == k); free(p[k]); p[k] = 0; } else { p[k] = malloc(8 + (s >> 8) % 5000); *(int*)p[k] = k; } } const char* v; size_t n = sizeof v; CHECK(!mallctl("version", &v, &n, 0, 0)); puts("ok"); }
