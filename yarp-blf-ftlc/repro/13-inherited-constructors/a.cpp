#include <initializer_list>
struct B { B(std::initializer_list<int>) {} };
struct D { D() {} };
struct V : D, B { using D::D; using B::B; };
int main() { V v{1, 2}; }
