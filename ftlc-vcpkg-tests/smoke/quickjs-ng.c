// flags: -funsigned-char
#include <quickjs.h>
#include "check.h"
int main(void) { JSRuntime* r = JS_NewRuntime(); JSContext* c = JS_NewContext(r); const char* s = "class A{#x=3;get x(){return this.#x}}; const g=function*(){yield* [1,2,3]}; JSON.stringify({a:new A().x,s:[...g()].map(x=>x**2),r:'2026-12'.match(/(?<y>\\d+)-/).groups.y,b:(2n**70n).toString(),m:[...new Map([[1,2]])],f:0.1+0.2})"; JSValue v = JS_Eval(c, s, strlen(s), "t", JS_EVAL_TYPE_GLOBAL); CHECK(!JS_IsException(v)); puts(JS_ToCString(c, v)); JSValue e = JS_Eval(c, "x.y.z", 5, "t", JS_EVAL_TYPE_GLOBAL); CHECK(JS_IsException(e)); puts(JS_ToCString(c, JS_GetException(c))); }
