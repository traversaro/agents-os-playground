#include <cmark.h>
#include "check.h"
int main(void) { const char* s = "# T\n\n1. a\n2. *b* **c**\n\n> q `x<y`\n\n[l](u \"t\") <http://a.b>\n"; puts(cmark_markdown_to_html(s, strlen(s), 0)); cmark_node* d = cmark_parse_document(s, strlen(s), 0); puts(cmark_render_xml(d, 0)); puts(cmark_render_commonmark(d, 0, 40)); }
