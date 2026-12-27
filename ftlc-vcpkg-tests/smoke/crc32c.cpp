#include <crc32c/crc32c.h>
#include "check.h"
int main() { CHECK(crc32c::Crc32c("123456789", 9) == 0xe3069283u); static unsigned char b[10000]; fill(b, sizeof b); unsigned a = crc32c::Crc32c(b, 10000); CHECK(crc32c::Extend(crc32c::Crc32c(b, 777), b + 777, 9223) == a); printf("%08x\n", a); }
