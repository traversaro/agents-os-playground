#include <boost/signals2.hpp>
#include "check.h"
int main() { boost::signals2::signal<int(int)> s; s.connect([](int x) { return x + 1; }); auto c = s.connect([](int x) { return x * 10; }); CHECK(*s(4) == 40); c.disconnect(); CHECK(*s(4) == 5); { boost::signals2::scoped_connection k(s.connect([](int) { return -1; })); CHECK(*s(0) == -1); } CHECK(s.num_slots() == 1); puts("ok"); }
