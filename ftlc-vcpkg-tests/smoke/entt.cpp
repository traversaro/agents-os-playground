#include <entt/entt.hpp>
#include "check.h"
struct P { float x; }; struct V { float d; };
int main() { entt::registry r; for (int i = 0; i < 100; i++) { auto e = r.create(); r.emplace<P>(e, i * 1.f); if (i % 2) r.emplace<V>(e, .5f); } int n = 0; float s = 0; for (auto [e, p, v] : r.view<P, V>().each()) { p.x += v.d; s += p.x; n++; } CHECK(n == 50 && s == 2525); entt::dispatcher d; struct E { int v; }; struct L { int t = 0; void on(const E& e) { t += e.v; } } l; d.sink<E>().connect<&L::on>(l); d.trigger(E{5}); CHECK(l.t == 5); printf("%d %.1f\n", n, s); }
