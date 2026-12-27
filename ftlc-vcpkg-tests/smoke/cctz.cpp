#include <cctz/civil_time.h>
#include <cctz/time_zone.h>
#include "check.h"
int main() { cctz::time_zone z; CHECK(cctz::load_time_zone("Europe/Rome", &z)); auto t = cctz::convert(cctz::civil_second(2026, 7, 1, 12, 0, 0), z); puts(cctz::format("%Y-%m-%d %H:%M:%S %z %Z", t, cctz::utc_time_zone()).c_str()); puts(cctz::format("%F %T %Ez", t, z).c_str()); CHECK(cctz::civil_day(2026, 3, 1) - cctz::civil_day(2026, 2, 1) == 28); std::chrono::system_clock::time_point p; CHECK(cctz::parse("%F %H", "2026-12-27 05", z, &p) && !cctz::parse("%F", "xx", z, &p)); }
