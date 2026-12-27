#include <frozen/unordered_map.h>
#include <frozen/string.h>
#include <frozen/set.h>
#include "check.h"
constexpr frozen::unordered_map<frozen::string, int, 4> m = {{"one", 1}, {"two", 2}, {"three", 3}, {"four", 4}}; constexpr frozen::set<int, 3> s = {5, 1, 9}; static_assert(m.at("two") == 2 && s.count(9));
int main() { CHECK(m.at("four") == 4 && m.count("five") == 0 && *s.begin() == 1); puts("ok"); }
