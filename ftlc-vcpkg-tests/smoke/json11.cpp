#include <json11.hpp>
#include "check.h"
using json11::Json;
int main() { std::string e; auto j = Json::parse("{\"b\":[1,2.5,null],\"a\":\"\\u00e9\"}", e); CHECK(e.empty() && j["b"][1].number_value() == 2.5); puts(j.dump().c_str()); CHECK(Json::parse("[1,", e).is_null() && !e.empty()); puts(e.c_str()); CHECK(Json(Json::array{1, "x"}) == Json::parse("[1,\"x\"]", e)); }
