#include <boost/hana.hpp>
#include "check.h"
namespace hana = boost::hana; struct S { BOOST_HANA_DEFINE_STRUCT(S, (int, a), (double, b)); };
int main() { auto t = hana::make_tuple(1, 'c', 2.5); static_assert(hana::length(t) == hana::size_c<3>); CHECK(hana::unpack(t, [](auto... x) { return (x + ...); }) == 102.5); S s{3, 4.5}; hana::for_each(s, hana::fuse([](auto n, auto v) { printf("%s=%g\n", hana::to<char const*>(n), (double)v); })); }
