#include <city.h>
#include "check.h"
int main() { static unsigned char b[2000]; fill(b, sizeof b); for (int n : {0, 5, 16, 33, 64, 100, 2000}) printf("%d %016llx %08x\n", n, (unsigned long long)CityHash64((char*)b, n), CityHash32((char*)b, n)); }
