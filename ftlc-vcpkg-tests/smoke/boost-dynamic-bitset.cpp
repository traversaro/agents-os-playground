#include <boost/dynamic_bitset.hpp>
#include "check.h"
int main() { boost::dynamic_bitset<> b(150), c(150); for (int i = 0; i < 150; i += 3) b.set(i); for (int i = 0; i < 150; i += 5) c.set(i); CHECK((b & c).count() == 10 && (b | c).count() == 70); CHECK((b << 4).test(7)); std::string s; to_string(b ^ c, s); puts(s.c_str()); CHECK(b.find_next(9) == 12); }
