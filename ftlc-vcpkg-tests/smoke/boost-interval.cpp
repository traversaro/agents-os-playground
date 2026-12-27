#include <boost/numeric/interval.hpp>
#include "check.h"
int main() { using I = boost::numeric::interval<double>; I a(1, 2), b(-3, 4); I c = a * b + a; CHECK(c.lower() <= -5 && c.upper() >= 10); I d = I(1) / I(3); CHECK(d.lower() < d.upper() && d.lower() * 3 <= 1 && d.upper() * 3 >= 1); I s = sqrt(I(2)); CHECK(s.lower() < s.upper()); printf("%a %a\n", d.lower(), d.upper()); }
