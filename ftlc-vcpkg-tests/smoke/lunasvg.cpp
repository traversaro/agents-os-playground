// include: lunasvg
#include <lunasvg.h>
#include "check.h"
int main() { auto d = lunasvg::Document::loadFromData("<svg width='40' height='30'><rect x='10' y='10' width='20' height='10' fill='#f00'/></svg>"); CHECK(d && d->width() == 40); auto b = d->renderToBitmap(); CHECK(b.width() == 40 && b.height() == 30); int n = 0; for (int y = 0; y < 30; y++) { auto* p = (unsigned*)(b.data() + y * b.stride()); for (int x = 0; x < 40; x++) n += p[x] == 0xffff0000; } CHECK(n == 200); puts("ok"); }
