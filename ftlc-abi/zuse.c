// Calls conda-forge's zlib shared library.
#include <stdio.h>
#define Z(n) __attribute__((import_module(ZLIB_LIB), import_name(#n)))
Z(zlibVersion) const char* zlibVersion(void);
Z(crc32) unsigned crc32(unsigned, const unsigned char*, unsigned);
int main(void) { printf("zlib %s crc32=%08x (cbf43926)\n", zlibVersion(), crc32(0, (const unsigned char*)"123456789", 9)); }
