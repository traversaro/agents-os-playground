#include <boost/chrono.hpp>
#include "check.h"
int main() { using namespace boost::chrono; auto a = steady_clock::now(); milliseconds m = duration_cast<milliseconds>(seconds(3) + microseconds(4500)); CHECK(m.count() == 3004); auto p = process_cpu_clock::now(); (void)p; CHECK(steady_clock::now() >= a); CHECK(ceil<seconds>(m).count() == 4 && round<seconds>(m).count() == 3); puts("ok"); }
