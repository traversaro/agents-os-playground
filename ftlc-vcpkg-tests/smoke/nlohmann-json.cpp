#include <nlohmann/json.hpp>
#include <map>
#include "check.h"
using nlohmann::json; struct P { std::string n; int a; }; NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(P, n, a)
int main() { json j = json::parse(R"({"pi":3.141,"l":[1,0,2],"o":{"c":"USD","v":42.99},"n":null,"u":"\u00e9"})"); CHECK(j["l"][2] == 2 && j["o"]["v"].get<double>() == 42.99); j["p"] = P{"bob", 7}; CHECK(j["p"].get<P>().a == 7); puts(j.dump().c_str()); CHECK(json::from_cbor(json::to_cbor(j)) == j && json::from_msgpack(json::to_msgpack(j)) == j); json q = json::diff(j, json{{"pi", 3}}); CHECK(j.patch(q) == json({{"pi", 3}})); CHECK(j.at("/o/c"_json_pointer) == "USD"); try { (void)json::parse("[1,"); return 1; } catch (json::parse_error& e) { printf("%d\n", e.id); } }
