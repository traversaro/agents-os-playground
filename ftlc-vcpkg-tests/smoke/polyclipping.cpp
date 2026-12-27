#if __has_include(<polyclipping/clipper.hpp>)
#include <polyclipping/clipper.hpp>
#else
#include <clipper.hpp>
#endif
#include "check.h"
using namespace ClipperLib;
int main() { Path a, b; a << IntPoint(0,0) << IntPoint(100,0) << IntPoint(100,100) << IntPoint(0,100); b << IntPoint(50,50) << IntPoint(150,50) << IntPoint(150,150) << IntPoint(50,150); ClipType t[] = {ctIntersection, ctUnion, ctDifference, ctXor}; double e[] = {2500, 17500, 7500, 15000}; for (int i = 0; i < 4; i++) { Clipper c; c.AddPath(a, ptSubject, true); c.AddPath(b, ptClip, true); Paths s; CHECK(c.Execute(t[i], s)); double A = 0; for (auto& p : s) A += Area(p); CHECK(A == e[i]); printf("%zu %.0f\n", s.size(), A); } ClipperOffset o; o.AddPath(a, jtMiter, etClosedPolygon); Paths s; o.Execute(s, 10); CHECK(Area(s[0]) == 14400); }
