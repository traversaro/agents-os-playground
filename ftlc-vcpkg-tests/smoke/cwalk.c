#include <cwalk.h>
#include "check.h"
int main(void) { char b[200]; cwk_path_set_style(CWK_STYLE_UNIX); cwk_path_normalize("/var/./log/../x//y", b, 200); puts(b); cwk_path_get_relative("/a/b/c", "/a/d", b, 200); puts(b); cwk_path_change_extension("f/t.txt", "md", b, 200); puts(b); const char* n; size_t l; cwk_path_get_basename("/q/w.e", &n, &l); CHECK(l == 3 && !memcmp(n, "w.e", 3)); }
