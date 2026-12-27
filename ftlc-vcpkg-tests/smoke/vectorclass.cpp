// flags: -mavx2 -mfma
#if __has_include(<vectorclass/vectorclass.h>)
#include <vectorclass/vectorclass.h>
#else
#include <vectorclass.h>
#endif
#include "check.h"
int main() { Vec8i a(1, 2, 3, 4, 5, 6, 7, 8); Vec8i b = a * a + 1; CHECK(horizontal_add(b) == 212); Vec4d d(1, 4, 9, 16); CHECK(horizontal_add(sqrt(d)) == 10); Vec8i c = select(a > 4, a, -a); int o[8]; c.store(o); for (int x : o) printf("%d ", x); puts(""); }
