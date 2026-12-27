// include: sigc++-3.0
#include <sigc++/sigc++.h>
#include "check.h"
struct T : sigc::trackable { int n = 0; void on(int x) { n += x; } };
int main() { sigc::signal<void(int)> s; int k = 0; auto c = s.connect([&](int x) { k += x; }); { T t; s.connect(sigc::mem_fun(t, &T::on)); s.emit(3); CHECK(t.n == 3 && s.size() == 2); } CHECK(s.size() == 1); c.disconnect(); s.emit(5); CHECK(k == 3); puts("ok"); }
