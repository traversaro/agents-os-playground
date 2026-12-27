#include <boost/decimal.hpp>
#include <iostream>
#include "check.h"
int main() { using namespace boost::decimal; decimal64_t a("0.1"), b("0.2"); CHECK(a + b == decimal64_t("0.3")); std::cout << a * b << " " << sqrt(decimal64_t(2)) << "\n"; }
