#include <fast_float/fast_float.h>
#include <cmath>
#include "check.h"
int main() { const char* t[] = {"3.1416", "1e-320", "2.2250738585072014e-308", "1.7976931348623157e308", "-0.0", "9007199254740993", "123456789012345678901234567890e-10", "inf"}; for (auto s : t) { double d; auto r = fast_float::from_chars(s, s + strlen(s), d); CHECK(r.ec == std::errc()); CHECK(d == strtod(s, 0)); printf("%s %a\n", s, d); } double d; CHECK(fast_float::from_chars("x", "x" + 1, d).ec != std::errc()); }
