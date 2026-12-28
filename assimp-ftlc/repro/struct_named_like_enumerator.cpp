struct C { enum Type { P }; struct P { int v; }; struct P p; void f(); };
inline void C::f() { if (p.v) p = {}; Type t = P; (void)t; }
int main() { C c{}; c.f(); return c.p.v; }
