#include <simdjson.h>
#include "check.h"
using namespace simdjson;
int main() { auto j = R"({"a":[1,2,3.25,-4e3],"b":{"c":"h\u00e9llo\n","d":true,"e":null},"big":18446744073709551615})"_padded; dom::parser p; dom::element d; CHECK(!p.parse(j).get(d)); double s = 0; for (double x : d["a"]) s += x; std::string_view c = d["b"]["c"]; printf("%.2f %.*s %llu\n", s, (int)c.size(), c.data(), (unsigned long long)uint64_t(d["big"])); ondemand::parser q; auto o = q.iterate(j); double t = 0; for (double x : o["a"]) t += x; CHECK(t == s); auto bad = R"({"a":[1,2)"_padded; CHECK(p.parse(bad).error()); CHECK(validate_utf8("\xc3\xa9", 2) && !validate_utf8("\xc3", 1)); }
