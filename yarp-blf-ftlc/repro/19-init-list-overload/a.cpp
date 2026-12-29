#include <string>
#include <vector>
struct S { S(const std::string&) {} };
int f(const std::vector<S>&) { return 1; }
int f(const std::vector<std::string>&) { return 0; }
int main() { return f({"a", "b", "c"}); }
