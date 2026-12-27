#include <parson.h>
#include "check.h"
int main(void) { JSON_Value* v = json_parse_string("{\"a\":{\"b\":[1,2,{\"c\":\"d\"}]},\"n\":1.25}"); CHECK(v); JSON_Object* o = json_object(v); CHECK(json_object_dotget_array(o, "a.b") && json_object_get_number(o, "n") == 1.25); json_object_dotset_string(o, "x.y", "z\"/"); puts(json_serialize_to_string(v)); CHECK(!json_parse_string("{\"a\":}")); CHECK(json_value_equals(v, json_value_deep_copy(v))); }
