// This file does not include v.h: m::g is not declared here
int g(int) { return 0; }
namespace m { int f() { return g(1); } }
int main() { return m::f(); }
