#include <inja/inja.hpp>
#include "check.h"
int main() { nlohmann::json d = {{"n", "W"}, {"l", {1, 2, 3}}}; puts(inja::render("Hi {{ upper(n) }}{% for x in l %}{% if x > 1 %} {{ loop.index }}:{{ x * 2 }}{% endif %}{% endfor %} {{ length(l) }}", d).c_str()); try { inja::render("{{ zz }}", d); return 1; } catch (const std::exception& e) { puts(e.what()); } }
