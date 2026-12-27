#include <md4c-html.h>
#include "check.h"
static void o(const MD_CHAR* t, MD_SIZE n, void* u) { fwrite(t, 1, n, stdout); }
int main(void) { const char* s = "# Title\n\nSome *em* **strong** `code` [l](http://x.y \"t\")\n\n- a\n- b\n  1. c\n\n| h | i |\n|---|:-:|\n| 1 | 2 |\n\n```c\nint x < 3;\n```\n> q &amp; ~~s~~\n"; CHECK(!md_html(s, strlen(s), o, 0, MD_DIALECT_GITHUB, 0)); }
