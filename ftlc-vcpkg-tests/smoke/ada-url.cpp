#include <ada.h>
#include "check.h"
int main() { auto u = ada::parse<ada::url_aggregator>("https://user:p@www.g\xc3\xb6\xc3\xb6gle.com:443/a/../b c?x=1#f"); CHECK(u); puts(std::string(u->get_href()).c_str()); u->set_port("8080"); u->set_pathname("/z"); puts(std::string(u->get_href()).c_str()); CHECK(!ada::parse<ada::url_aggregator>("http://[::zz]/")); auto b = ada::parse<ada::url_aggregator>("../q", &*u); puts(std::string(b->get_href()).c_str()); }
