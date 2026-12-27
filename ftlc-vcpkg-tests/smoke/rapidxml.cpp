#include <rapidxml/rapidxml.hpp>
#include "check.h"
int main() { char s[] = "<r a='1'><c k=\"v&amp;w\">t</c><c/></r>"; rapidxml::xml_document<> d; d.parse<0>(s); int n = 0; for (auto* c = d.first_node("r")->first_node("c"); c; c = c->next_sibling("c")) { n++; printf("%s|%s\n", c->value(), c->first_attribute() ? c->first_attribute()->value() : "-"); } CHECK(n == 2); char b[] = "<r><c></r>"; try { d.parse<rapidxml::parse_validate_closing_tags>(b); return 1; } catch (rapidxml::parse_error& e) { puts(e.what()); } }
