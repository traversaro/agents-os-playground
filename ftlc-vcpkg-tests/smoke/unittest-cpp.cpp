#if __has_include(<UnitTest++/UnitTest++.h>)
#include <UnitTest++/UnitTest++.h>
#else
#include <UnitTestPP/UnitTestPP.h>
#endif
TEST(Ok) { CHECK_EQUAL(4, 2 + 2); CHECK_CLOSE(1., 1.0001, .01); CHECK_THROW(throw 5, int); }
struct F { int x = 3; }; TEST_FIXTURE(F, Fix) { CHECK(x == 3); }
int main() { return UnitTest::RunAllTests() ; }
