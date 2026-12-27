#include <CLI/CLI.hpp>
#include "check.h"
int main() { CLI::App app{"t"}; int n = 0; std::vector<std::string> f; bool v = false; double d = 0; app.add_option("-n,--num", n)->check(CLI::Range(1, 9)); app.add_option("files", f); app.add_flag("-v", v); auto* s = app.add_subcommand("sub"); s->add_option("--d", d)->required(); app.parse("-n 5 -v a b sub --d 2.5", false); CHECK(n == 5 && v && f.size() == 2 && s->parsed() && d == 2.5); try { app.parse("-n 50", false); return 1; } catch (const CLI::ParseError& e) { printf("%s: %s\n", e.get_name().c_str(), e.what()); } }
