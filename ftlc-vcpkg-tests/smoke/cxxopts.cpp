#include <cxxopts.hpp>
#include "check.h"
int main() { cxxopts::Options o("p", "d"); o.add_options()("v,verbose", "V")("i,int", "I", cxxopts::value<int>()->default_value("3"))("l", "L", cxxopts::value<std::vector<double>>()); const char* a[] = {"p", "-v", "--int=8", "-l", "1.5,2"}; auto r = o.parse(5, a); CHECK(r.count("v") == 1 && r["int"].as<int>() == 8 && r["l"].as<std::vector<double>>()[1] == 2); puts(o.help().c_str()); const char* b[] = {"p", "--nope"}; try { o.parse(2, b); return 1; } catch (const std::exception& e) { puts("rejected"); } }
