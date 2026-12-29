struct B { typedef int I; };
struct I : B { bool eq(const I&) const { return true; } };
int main() { I i; return i.eq(i) ? 0 : 1; }
