#include <cjson/cJSON.h>
#include "check.h"
int main(void) { cJSON* j = cJSON_Parse("{\"a\":[1,2.5,-3e2],\"s\":\"\\u00e9\\n\",\"b\":true,\"n\":null,\"o\":{\"x\":9007199254740991}}"); CHECK(j); CHECK(cJSON_GetArrayItem(cJSON_GetObjectItem(j, "a"), 2)->valuedouble == -300); cJSON_AddStringToObject(j, "new", "v\"q"); char* s = cJSON_PrintUnformatted(j); puts(s); cJSON* k = cJSON_Parse(s); CHECK(cJSON_Compare(j, k, 1)); CHECK(!cJSON_Parse("{\"a\":}")); }
