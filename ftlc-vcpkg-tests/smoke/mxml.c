// include: libmxml4
#include <mxml.h>
#include "check.h"
int main(void) { mxml_node_t* x = mxmlNewXML("1.0"); mxml_node_t* r = mxmlNewElement(x, "r"); mxmlElementSetAttr(r, "a", "1<2"); mxmlNewOpaque(mxmlNewElement(r, "n"), "t&t"); CHECK(!strcmp(mxmlElementGetAttr(r, "a"), "1<2") && !strcmp(mxmlGetElement(r), "r")); mxml_node_t* n = mxmlFindElement(x, x, "n", 0, 0, MXML_DESCEND_ALL); CHECK(n && !strcmp(mxmlGetOpaque(n), "t&t")); mxmlDelete(x); puts("ok"); }
