#include <benchmark/benchmark.h>
#include "check.h"
static int runs; static void B(benchmark::State& s) { for (auto _ : s) { int x = 0; for (int i = 0; i < s.range(0); i++) benchmark::DoNotOptimize(x += i); runs++; } } BENCHMARK(B)->Arg(8)->Iterations(100);
struct R : benchmark::BenchmarkReporter { int n = 0; bool ReportContext(const Context&) override { return true; } void ReportRuns(const std::vector<Run>& r) override { for (auto& x : r) { n++; printf("%s %ld\n", x.benchmark_name().c_str(), (long)x.iterations); } } };
int main(int c, char** v) { benchmark::Initialize(&c, v); R r; CHECK(benchmark::RunSpecifiedBenchmarks(&r) == 1 && r.n == 1 && runs == 100); }
