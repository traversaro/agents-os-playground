#include <boost/coroutine2/all.hpp>
#include "check.h"
int main() { using C = boost::coroutines2::coroutine<int>; C::pull_type p([](C::push_type& s) { for (int i = 1; i < 6; i++) s(i * i); }); int t = 0; for (int x : p) t += x; CHECK(t == 55); puts("ok"); }
