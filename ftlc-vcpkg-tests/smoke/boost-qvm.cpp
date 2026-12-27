#include <boost/qvm.hpp>
#include <cmath>
#include "check.h"
int main() { using namespace boost::qvm; vec<double, 3> v = {{1, 0, 0}}; mat<double, 3, 3> m = rotz_mat<3>(M_PI / 2); vec<double, 3> r = m * v; CHECK(std::abs(r.a[1] - 1) < 1e-12 && std::abs(r.a[0]) < 1e-12); vec<double, 3> w = {{0, 1, 0}}; vec<double, 3> c = cross(v, w); CHECK(c.a[2] == 1 && dot(v, w) == 0); quat<double> q = rotz_quat(M_PI / 2); vec<double, 3> k = q * v; CHECK(std::abs(k.a[1] - 1) < 1e-12); puts("ok"); }
