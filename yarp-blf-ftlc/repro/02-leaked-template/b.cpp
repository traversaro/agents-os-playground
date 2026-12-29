#include "h.h"
M operator*(const M& a, double) { return a; }
namespace m {}
using namespace m;
M f(const M& a) { return a * 100; }
int main() { f(M()); }
