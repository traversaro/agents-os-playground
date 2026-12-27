#include <boost/unordered/unordered_flat_map.hpp>
#include <boost/unordered_map.hpp>
#include <string>
#include "check.h"
int main() { boost::unordered_flat_map<int, int> f; boost::unordered_map<std::string, int> m; for (int i = 0; i < 20000; i++) { f[i * 31] = i; m["k" + std::to_string(i % 500)]++; } CHECK(f.size() == 20000 && m.size() == 500 && m["k7"] == 40); long s = 0; for (auto& [k, v] : f) s += v; CHECK(s == 199990000); for (int i = 0; i < 20000; i += 2) f.erase(i * 31); CHECK(f.size() == 10000 && !f.contains(0) && f.at(31) == 1); puts("ok"); }
