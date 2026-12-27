#include <cereal/archives/binary.hpp>
#include <cereal/archives/json.hpp>
#include <cereal/types/map.hpp>
#include <cereal/types/string.hpp>
#include <cereal/types/vector.hpp>
#include <cereal/types/memory.hpp>
#include <sstream>
#include "check.h"
struct R { int x; std::map<std::string, std::vector<double>> m; std::shared_ptr<int> p; template <class A> void serialize(A& a) { a(CEREAL_NVP(x), CEREAL_NVP(m), CEREAL_NVP(p)); } };
int main() { R r{7, {{"a", {1, 2.5}}, {"b", {}}}, std::make_shared<int>(9)}, s{}, u{}; std::stringstream b, j; { cereal::BinaryOutputArchive o(b); o(r); } { cereal::BinaryInputArchive i(b); i(s); } CHECK(s.x == 7 && s.m == r.m && *s.p == 9); { cereal::JSONOutputArchive o(j); o(r); } puts(j.str().c_str()); { cereal::JSONInputArchive i(j); i(u); } CHECK(u.m == r.m); }
