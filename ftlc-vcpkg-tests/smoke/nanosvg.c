#include <stdio.h>
#include <string.h>
#include <math.h>
#if __has_include(<nanosvg/nanosvg.h>)
#include <nanosvg/nanosvg.h>
#include <nanosvg/nanosvgrast.h>
#else
#include <nanosvg.h>
#include <nanosvgrast.h>
#endif
#include "check.h"
int main(void) { char s[] = "<svg width='40' height='30'><rect x='10' y='10' width='20' height='10' fill='#ff0000'/><circle cx='5' cy='5' r='3' fill='blue'/></svg>"; NSVGimage* m = nsvgParse(s, "px", 96); CHECK(m && m->width == 40 && m->shapes && m->shapes->next && !m->shapes->next->next); static unsigned char p[40 * 30 * 4]; NSVGrasterizer* r = nsvgCreateRasterizer(); nsvgRasterize(r, m, 0, 0, 1, p, 40, 30, 160); int n = 0; for (int i = 0; i < 1200; i++) n += p[4 * i] == 255 && p[4 * i + 3] == 255; CHECK(n == 200 && p[(5 * 40 + 5) * 4 + 2] == 255); printf("%d\n", n); }
