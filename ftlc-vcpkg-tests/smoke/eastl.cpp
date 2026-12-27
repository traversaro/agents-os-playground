#include <EASTL/vector.h>
#include <EASTL/hash_map.h>
#include <EASTL/string.h>
#include <EASTL/sort.h>
#include <EASTL/fixed_vector.h>
#include "check.h"
void* operator new[](size_t n, const char*, int, unsigned, const char*, int) { return malloc(n); } void* operator new[](size_t n, size_t a, size_t, const char*, int, unsigned, const char*, int) { return aligned_alloc(a, (n + a - 1) / a * a); }
int main() { eastl::vector<int> v; for (int i = 0; i < 1000; i++) v.push_back(i * 7919 % 1000); eastl::sort(v.begin(), v.end()); for (int i = 0; i < 1000; i++) CHECK(v[i] == i); eastl::hash_map<eastl::string, int> m; for (int i = 0; i < 100; i++) m[eastl::string("k") + char('0' + i % 10)]++; CHECK(m.size() == 10 && m["k3"] == 10); eastl::fixed_vector<int, 4> f; for (int i = 0; i < 9; i++) f.push_back(i); CHECK(f.size() == 9 && f.has_overflowed()); puts("ok"); }
