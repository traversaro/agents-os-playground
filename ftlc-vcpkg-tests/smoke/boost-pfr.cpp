#include <boost/pfr.hpp>
#include "check.h"
struct S { int a; double b; char c; };
int main() { S s{1, 2.5, 'x'}; static_assert(boost::pfr::tuple_size_v<S> == 3); CHECK(boost::pfr::get<1>(s) == 2.5); double t = 0; boost::pfr::for_each_field(s, [&](auto& f) { t += f; }); CHECK(t == 123.5); CHECK(boost::pfr::eq(s, S{1, 2.5, 'x'})); puts(std::string(boost::pfr::get_name<0, S>()).c_str()); }
