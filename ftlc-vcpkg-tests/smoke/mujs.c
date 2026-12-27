#include <mujs.h>
#include "check.h"
static void pr(js_State* J) { puts(js_tostring(J, 1)); js_pushundefined(J); }
int main(void) { js_State* J = js_newstate(0, 0, JS_STRICT); js_newcfunction(J, pr, "print", 1); js_setglobal(J, "print"); CHECK(!js_dostring(J, "function f(n){return n<2?n:f(n-1)+f(n-2)} print(f(18)); print(JSON.stringify({a:[1,2.5],b:'x'.toUpperCase()})); print('a1b22'.replace(/\\d+/g,'#')); try{null.x}catch(e){print(e.name)} print(0.1+0.2)")); js_freestate(J); }
