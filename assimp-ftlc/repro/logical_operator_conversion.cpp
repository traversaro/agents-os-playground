#include <vector>
struct S : std::vector<int> { operator bool() const { return true; } };
int main() { S a; return a && true ? 0 : 1; }
