struct S {};
int operator<<(S, int i) { return i; }
struct T { int v; T(int i) : v(i) {} };
int main() { T t(S() << 0); return t.v; }
