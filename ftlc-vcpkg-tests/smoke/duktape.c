#include <duktape.h>
#include "check.h"
int main(void) { duk_context* c = duk_create_heap_default(); const char* s = "var a=[3,1,2].sort().map(function(x){return x*x}); JSON.stringify({a:a,s:'x-y'.replace(/-(.)/,function(m,p){return p.toUpperCase()}),d:0.1+0.2,m:Math.pow(2,40)})"; CHECK(!duk_peval_string(c, s)); puts(duk_get_string(c, -1)); CHECK(duk_peval_string(c, "null.x")); puts(duk_safe_to_string(c, -1)); duk_destroy_heap(c); }
