#if __has_include(<lua.hpp>)
#include <lua.hpp>
#else
extern "C" {
#include <lua.h>
#include <lauxlib.h>
#include <lualib.h>
}
#endif
#include "check.h"
static int add(lua_State* L) { lua_pushinteger(L, luaL_checkinteger(L, 1) + luaL_checkinteger(L, 2)); return 1; }
int main() { lua_State* L = luaL_newstate(); luaL_openlibs(L); lua_register(L, "add", add);
  const char* s = R"(local function fib(n) if n < 2 then return n end return fib(n-1)+fib(n-2) end
    print(fib(22), add(40,2)); local t = {} for i=1,100 do t[i]=(i*37)%101 end table.sort(t) print(t[1],t[50],#t)
    print(("hello world"):gsub("o","0"), string.format("%5.3f|%q", math.pi, "a\nb"))
    local co = coroutine.wrap(function() for i=1,3 do coroutine.yield(i*i) end end) print(co(),co(),co())
    print(select(2, pcall(function() error({code=5}) end)).code) print(select(2, pcall(error, "msg", 0)))
    local mt = setmetatable({}, {__index=function(_,k) return k.."!" end, __call=function(_,x) return x*2 end}) print(mt.foo, mt(21), 7//2, 7%-3, 1<<10, 10/4) collectgarbage())";
  int r = luaL_dostring(L, s); if (r) { printf("%s\n", lua_tostring(L, -1)); }
  CHECK(luaL_dostring(L, "x = = 1")); lua_close(L); return 0; }
