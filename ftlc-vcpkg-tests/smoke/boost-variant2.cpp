#include <boost/variant2/variant.hpp>
#include <string>
#include "check.h"
int main() { using V = boost::variant2::variant<int, std::string, double>; V a = 5, b = std::string("hi"); auto f = [](auto const& x) { if constexpr (std::is_same_v<std::decay_t<decltype(x)>, std::string>) return (int)x.size(); else return (int)x; }; CHECK(boost::variant2::visit(f, a) == 5 && boost::variant2::visit(f, b) == 2); a = 2.5; CHECK(a.index() == 2); try { boost::variant2::get<0>(a); return 1; } catch (std::exception&) { puts("ok"); } }
