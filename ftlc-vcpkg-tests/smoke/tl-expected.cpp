#include <tl/expected.hpp>
#include <string>
#include "check.h"
tl::expected<int, std::string> f(int x) { if (x < 0) return tl::make_unexpected("neg"); return x * 2; }
int main() { CHECK(f(4).map([](int v) { return v + 1; }).value() == 9); CHECK(f(-1).error() == "neg" && f(-1).value_or(5) == 5); CHECK(f(2).and_then(f).value() == 8); try { f(-1).value(); return 1; } catch (const tl::bad_expected_access<std::string>& e) { puts(e.error().c_str()); } }
