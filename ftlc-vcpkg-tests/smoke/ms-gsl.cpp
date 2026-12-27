#include <gsl/gsl>
#include "check.h"
int main() { int a[5] = {1, 2, 3, 4, 5}; gsl::span<int> s(a); int t = 0; for (int x : s.subspan(1, 3)) t += x; CHECK(t == 9); { auto f = gsl::finally([&] { t = 0; }); } CHECK(t == 0); try { (void)gsl::narrow<char>(1000); return 1; } catch (const gsl::narrowing_error&) { puts("narrowing"); } int v = 3; gsl::not_null<int*> p(&v); CHECK(*p == 3); }
