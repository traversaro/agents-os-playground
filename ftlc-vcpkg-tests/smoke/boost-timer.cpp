#include <boost/timer/timer.hpp>
#include "check.h"
int main() { boost::timer::cpu_timer t; volatile double x = 0; for (int i = 0; i < 20000000; i++) x += i; t.stop(); auto e = t.elapsed(); CHECK(e.wall > 0 && t.is_stopped() && e.user >= 0); CHECK(!t.format(3, "%w s").empty()); puts("ok"); }
