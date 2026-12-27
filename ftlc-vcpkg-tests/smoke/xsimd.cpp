// flags: -mavx2 -mfma
#include <xsimd/xsimd.hpp>
#include <cmath>
#include "check.h"
int main() { namespace xs = xsimd; using B = xs::batch<double, xs::avx2>; double a[4] = {1, 2, 3, 4}, o[4]; auto b = B::load_unaligned(a); (xs::sqrt(b) * b + xs::exp(b)).store_unaligned(o); for (int i = 0; i < 4; i++) CHECK(std::abs(o[i] - (std::sqrt(a[i]) * a[i] + std::exp(a[i]))) < 1e-12 * o[i]); CHECK(xs::reduce_add(b) == 10); auto m = b > B(2.5); CHECK(m.mask() == 12); xs::sin(b).store_unaligned(o); for (int i = 0; i < 4; i++) CHECK(std::abs(o[i] - std::sin(a[i])) < 1e-14); puts("ok"); }
