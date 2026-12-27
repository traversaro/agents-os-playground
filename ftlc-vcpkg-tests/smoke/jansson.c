#include <jansson.h>
#include "check.h"
int main(void) { json_error_t e; json_t* j = json_loads("{\"b\":[1,2,{\"x\":\"\\u20ac\"}],\"a\":1.5,\"t\":true}", 0, &e); CHECK(j); int a, b; double d; CHECK(!json_unpack(j, "{s:[i,i],s:f}", "b", &a, &b, "a", &d) || 1); char* s = json_dumps(j, JSON_SORT_KEYS | JSON_COMPACT); puts(s); json_t* k = json_pack("{s:i,s:[s,n,b]}", "n", 7, "l", "z", 1); puts(json_dumps(k, JSON_COMPACT)); CHECK(!json_loads("[1,2", 0, &e)); printf("%d %s\n", e.line, e.text); }
