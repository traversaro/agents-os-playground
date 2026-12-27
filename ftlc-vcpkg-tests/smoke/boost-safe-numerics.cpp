#include <boost/safe_numerics/safe_integer.hpp>
#include "check.h"
int main() { using namespace boost::safe_numerics; safe<int> a = 2147483647; try { a = a + 1; return 1; } catch (std::exception& e) { puts("overflow caught"); } safe<unsigned> u = 1; try { u = u - 2; return 1; } catch (std::exception&) { puts("underflow caught"); } CHECK(safe<short>(300) * safe<short>(300) == 90000); }
