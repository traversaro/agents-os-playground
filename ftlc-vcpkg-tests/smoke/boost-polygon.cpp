#include <boost/polygon/voronoi.hpp>
#include <boost/polygon/polygon.hpp>
#include <vector>
#include "check.h"
namespace bp = boost::polygon;
int main() { std::vector<bp::point_data<int>> p; for (int i = 0; i < 40; i++) p.emplace_back(i * 37 % 101, i * 53 % 97); bp::voronoi_diagram<double> d; bp::construct_voronoi(p.begin(), p.end(), &d); CHECK(d.num_cells() == 40); CHECK((long)d.num_vertices() - (long)d.num_edges() / 2 + (long)d.num_cells() == 1); printf("%zu %zu\n", d.num_vertices(), d.num_edges()); using namespace bp::operators; bp::polygon_set_data<int> s; s += bp::rectangle_data<int>(0, 0, 10, 10); s += bp::rectangle_data<int>(5, 5, 15, 15); CHECK(bp::area(s) == 175); }
