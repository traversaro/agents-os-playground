#include <magic_enum/magic_enum.hpp>
#include "check.h"
enum class C { Red = -3, Blue = 5, Green = 9 };
int main() { for (auto [v, n] : magic_enum::enum_entries<C>()) printf("%d %.*s\n", (int)v, (int)n.size(), n.data()); CHECK(magic_enum::enum_cast<C>("Blue") == C::Blue && !magic_enum::enum_cast<C>("X") && magic_enum::enum_count<C>() == 3); }
