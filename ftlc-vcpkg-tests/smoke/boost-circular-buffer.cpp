#include <boost/circular_buffer.hpp>
#include <numeric>
#include "check.h"
int main() { boost::circular_buffer<int> b(5); for (int i = 0; i < 12; i++) b.push_back(i); CHECK(b.front() == 7 && b.back() == 11 && std::accumulate(b.begin(), b.end(), 0) == 45); b.rotate(b.begin() + 2); b.set_capacity(3); for (int x : b) printf("%d ", x); puts(""); }
