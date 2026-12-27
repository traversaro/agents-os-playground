#include <tesselator.h>
#include <math.h>
#include "check.h"
int main(void) { TESStesselator* t = tessNewTess(0); float a[] = {0, 0, 10, 0, 10, 10, 0, 10}, h[] = {3, 3, 3, 7, 7, 7, 7, 3}; tessAddContour(t, 2, a, 8, 4); tessAddContour(t, 2, h, 8, 4); CHECK(tessTesselate(t, TESS_WINDING_ODD, TESS_POLYGONS, 3, 2, 0)); const float* v = tessGetVertices(t); const int* e = tessGetElements(t); int n = tessGetElementCount(t); double A = 0; for (int i = 0; i < n; i++) { const float *p = v + 2 * e[3 * i], *q = v + 2 * e[3 * i + 1], *r = v + 2 * e[3 * i + 2]; A += fabs((q[0] - p[0]) * (r[1] - p[1]) - (r[0] - p[0]) * (q[1] - p[1])) / 2; } CHECK(fabs(A - 84) < 1e-4); printf("%d triangles\n", n); }
