#include <tuple>
struct S : std::tuple<int, int> { using std::tuple<int, int>::tuple; };
namespace std { template <size_t I> int get(const S&) { return 0; } }
int main() { S s(1, 2); return std::get<0>(s); }
