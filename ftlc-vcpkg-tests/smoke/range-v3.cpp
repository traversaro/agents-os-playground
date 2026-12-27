#include <range/v3/all.hpp>
#include "check.h"
int main() { using namespace ranges; auto v = views::iota(1, 30) | views::filter([](int x) { return x % 3 == 0; }) | views::transform([](int x) { return x * x; }) | to<std::vector>(); CHECK(v.size() == 9 && accumulate(v, 0) == 2565); for (auto c : v | views::chunk(4)) printf("%d ", accumulate(c, 0)); puts(""); std::vector<int> a{5, 3, 1, 4}; sort(a, std::greater<>{}); for (auto [i, x] : views::enumerate(a)) printf("%d:%d ", (int)i, x); puts(""); }
