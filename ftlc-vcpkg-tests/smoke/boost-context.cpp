#include <boost/context/fiber.hpp>
#include "check.h"
namespace ctx = boost::context;
int main() { int a = 0; ctx::fiber f{[&](ctx::fiber&& s) { int x = 0, y = 1; for (;;) { a = x; s = std::move(s).resume(); int t = x + y; x = y; y = t; } return std::move(s); }}; for (int i = 0; i < 10; i++) { f = std::move(f).resume(); printf("%d ", a); } puts(""); CHECK(a == 34); }
