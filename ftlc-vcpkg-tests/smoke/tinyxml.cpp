#include <tinyxml.h>
#include "check.h"
int main() { TiXmlDocument d; d.Parse("<?xml version='1.0'?><r><a x='5'>t&lt;</a><!-- c --><b/></r>"); CHECK(!d.Error()); int x = 0; auto* a = d.RootElement()->FirstChildElement("a"); a->QueryIntAttribute("x", &x); CHECK(x == 5 && !strcmp(a->GetText(), "t<")); a->SetAttribute("y", "\"q\""); TiXmlPrinter p; d.Accept(&p); puts(p.CStr()); TiXmlDocument e; e.Parse("<r><a></r>"); CHECK(e.Error()); puts(e.ErrorDesc()); }
