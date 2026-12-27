#include <boost/crc.hpp>
#include "check.h"
int main() { boost::crc_32_type c; c.process_bytes("123456789", 9); CHECK(c.checksum() == 0xcbf43926); boost::crc_ccitt_false_t d; d.process_bytes("123456789", 9); CHECK(d.checksum() == 0x29b1); boost::crc_optimal<64, 0x42F0E1EBA9EA3693ull, 0, 0, false, false> e; e.process_bytes("123456789", 9); printf("%llx\n", (unsigned long long)e.checksum()); }
