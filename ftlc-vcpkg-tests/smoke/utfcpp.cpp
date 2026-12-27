#include <utf8cpp/utf8.h>
#include <vector>
#include "check.h"
int main() { std::string s = "a\xc3\xa9\xe2\x82\xac\xf0\x9f\x98\x80"; std::vector<unsigned short> u; utf8::utf8to16(s.begin(), s.end(), std::back_inserter(u)); CHECK(u.size() == 5 && u[2] == 0x20ac); std::string b; utf8::utf16to8(u.begin(), u.end(), std::back_inserter(b)); CHECK(b == s && utf8::distance(s.begin(), s.end()) == 4); std::string x = "a\xff" "b"; CHECK(!utf8::is_valid(x.begin(), x.end())); std::string r; utf8::replace_invalid(x.begin(), x.end(), std::back_inserter(r), '?'); puts(r.c_str()); }
