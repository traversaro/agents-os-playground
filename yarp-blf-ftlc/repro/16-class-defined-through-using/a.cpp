namespace a { namespace b { enum E { X }; struct S { struct P; }; } }
using namespace a::b;
struct S::P { b::E e; };
int main() { a::b::S::P p; p.e = a::b::X; return p.e; }
