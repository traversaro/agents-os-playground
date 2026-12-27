#include <simde/x86/avx2.h>
#include "check.h"
int main(void) { int a[8], o[8]; for (int i = 0; i < 8; i++) a[i] = i * i - 9; simde__m256i v = simde_mm256_loadu_si256((simde__m256i*)a); simde_mm256_storeu_si256((simde__m256i*)o, simde_mm256_abs_epi32(simde_mm256_add_epi32(v, simde_mm256_set1_epi32(1)))); for (int i = 0; i < 8; i++) { CHECK(o[i] == abs(a[i] + 1)); printf("%d ", o[i]); } puts(""); }
