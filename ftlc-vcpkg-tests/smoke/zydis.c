#include <Zydis/Zydis.h>
#include "check.h"
int main(void) { unsigned char d[] = {0x51, 0x8D, 0x45, 0xFF, 0x50, 0xFF, 0x75, 0x0C, 0xC5, 0xFD, 0x6F, 0x07, 0x0F, 0x05, 0xC3}; ZyanUSize o = 0; ZydisDisassembledInstruction i; ZyanU64 a = 0x1000; int n = 0; while (o < sizeof d && ZYAN_SUCCESS(ZydisDisassembleIntel(ZYDIS_MACHINE_MODE_LONG_64, a, d + o, sizeof d - o, &i))) { printf("%llx %s\n", (unsigned long long)a, i.text); o += i.info.length; a += i.info.length; n++; } CHECK(o == sizeof d && n == 7); }
