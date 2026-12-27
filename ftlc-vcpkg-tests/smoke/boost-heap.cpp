#include <boost/heap/fibonacci_heap.hpp>
#include <boost/heap/d_ary_heap.hpp>
#include "check.h"
int main() { boost::heap::fibonacci_heap<int> h; std::vector<decltype(h)::handle_type> v; for (int i = 0; i < 500; i++) v.push_back(h.push(i * 37 % 500)); h.increase(v[0], 1000); CHECK(h.top() == 1000); h.pop(); int l = 1 << 30; while (!h.empty()) { CHECK(h.top() <= l); l = h.top(); h.pop(); } boost::heap::d_ary_heap<int, boost::heap::arity<4>> d; for (int i = 0; i < 100; i++) d.push(i * 7 % 100); CHECK(d.top() == 99); puts("ok"); }
