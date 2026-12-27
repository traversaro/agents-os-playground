#include <nanoflann.hpp>
#include <vector>
#include "check.h"
struct C { std::vector<std::array<double, 3>> p; size_t kdtree_get_point_count() const { return p.size(); } double kdtree_get_pt(size_t i, size_t d) const { return p[i][d]; } template <class B> bool kdtree_get_bbox(B&) const { return false; } };
int main() { C c; unsigned s = 1; auto r = [&] { s = s * 1103515245 + 12345; return (s >> 16) % 1000 / 10.; }; for (int i = 0; i < 2000; i++) c.p.push_back({r(), r(), r()}); nanoflann::KDTreeSingleIndexAdaptor<nanoflann::L2_Simple_Adaptor<double, C>, C, 3> t(3, c); t.buildIndex(); for (int k = 0; k < 20; k++) { double q[3] = {r(), r(), r()}, d; decltype(t)::IndexType i; CHECK(t.knnSearch(q, 1, &i, &d) == 1); double b = 1e9; for (auto& p : c.p) b = std::min(b, (p[0]-q[0])*(p[0]-q[0])+(p[1]-q[1])*(p[1]-q[1])+(p[2]-q[2])*(p[2]-q[2])); CHECK(std::abs(b - d) < 1e-9); if (k < 3) printf("%.4f\n", d); } }
