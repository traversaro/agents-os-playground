#include <snappy.h>
#include "check.h"
int main() { std::string a(250000, 0), c, d; fill((unsigned char*)&a[0], a.size()); snappy::Compress(a.data(), a.size(), &c); CHECK(snappy::Uncompress(c.data(), c.size(), &d) && a == d); printf("%zu %08x\n", c.size(), fnv(c.data(), c.size())); CHECK(!snappy::Uncompress(c.data(), c.size() / 2, &d)); CHECK(snappy::IsValidCompressedBuffer(c.data(), c.size())); }
