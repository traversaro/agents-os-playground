#include <yyjson.h>
#include "check.h"
int main(void) { const char* s = "{\"a\":[1,-2,3.5e10,0.1],\"s\":\"\\ud83d\\ude00\"}"; yyjson_doc* d = yyjson_read(s, strlen(s), 0); CHECK(d); yyjson_val* r = yyjson_doc_get_root(d); CHECK(yyjson_arr_size(yyjson_obj_get(r, "a")) == 4); CHECK(yyjson_get_real(yyjson_arr_get(yyjson_obj_get(r, "a"), 3)) == .1); puts(yyjson_write(d, YYJSON_WRITE_PRETTY, 0)); CHECK(!yyjson_read("[1,]", 4, 0)); }
