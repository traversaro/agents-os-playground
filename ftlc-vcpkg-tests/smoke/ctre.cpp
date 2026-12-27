#include <ctre.hpp>
#include "check.h"
int main() { auto m = ctre::match<"(\\d{4})-(\\d{2})-(\\d{2})">("2026-12-27"); CHECK(m && m.get<1>().to_view() == "2026"); int n = 0; for (auto w : ctre::search_all<"[a-z]+">("ab 12 cde f")) { n++; printf("%s\n", w.to_string().c_str()); } CHECK(n == 3 && !ctre::match<"a+b">("aac")); }
