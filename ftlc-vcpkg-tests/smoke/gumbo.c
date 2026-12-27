#include <gumbo.h>
#include "check.h"
static void w(GumboNode* n, int d) { if (n->type == GUMBO_NODE_TEXT) { printf("%*s'%s'\n", d, "", n->v.text.text); return; } if (n->type != GUMBO_NODE_ELEMENT) return; printf("%*s<%s> %u\n", d, "", gumbo_normalized_tagname(n->v.element.tag), n->v.element.attributes.length); for (unsigned i = 0; i < n->v.element.children.length; i++) w(n->v.element.children.data[i], d + 1); }
int main(void) { GumboOutput* o = gumbo_parse("<title>x</title><p class=a>one<p>two &amp; <b>b<i>c</b>d</i><table><tr><td>1"); w(o->root, 0); printf("errors %d\n", o->errors.length > 0); gumbo_destroy_output(&kGumboDefaultOptions, o); }
