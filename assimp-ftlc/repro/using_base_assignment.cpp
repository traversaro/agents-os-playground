struct A { int v = 1; };
struct B : A { using A::operator=; };
int main() { B b; A a; a.v = 0; b = a; return b.v; }
