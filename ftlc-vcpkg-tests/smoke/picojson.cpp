#include <picojson/picojson.h>
#include "check.h"
int main() { picojson::value v; std::string e = picojson::parse(v, "{\"a\":[1,true,\"x\\u00e9\"],\"b\":-2.5}"); CHECK(e.empty() && v.get("a").get<picojson::array>().size() == 3 && v.get("b").get<double>() == -2.5); puts(v.serialize().c_str()); CHECK(!picojson::parse(v, "[1,").empty()); }
