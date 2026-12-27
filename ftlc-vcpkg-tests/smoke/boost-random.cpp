#include <boost/random.hpp>
#include <boost/random/random_device.hpp>
#include "check.h"
int main() { boost::random::mt19937 g(5489); unsigned x = 0; for (int i = 0; i < 10000; i++) x = g(); CHECK(x == 4123659995u); boost::random::normal_distribution<> n(3, 2); double s = 0; for (int i = 0; i < 20000; i++) s += n(g); CHECK(s / 20000 > 2.9 && s / 20000 < 3.1); boost::random::uniform_int_distribution<> d(1, 6); for (int i = 0; i < 10; i++) printf("%d", d(g)); puts(""); boost::random::random_device r; r(); }
