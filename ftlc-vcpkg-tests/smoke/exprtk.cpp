#include <exprtk.hpp>
#include "check.h"
int main() { double x = 1.5; exprtk::symbol_table<double> t; t.add_variable("x", x); t.add_constants(); exprtk::expression<double> e; e.register_symbol_table(t); exprtk::parser<double> p; const char* s[] = {"clamp(-1,sin(2*pi*x)+cos(x/2*pi),1)", "var s:=0; for(var i:=0;i<10;i+=1){s+=i*x}; s", "if(x>1,'abc'=='abc',0)"}; for (auto q : s) { CHECK(p.compile(q, e)); printf("%.8f\n", e.value()); } CHECK(!p.compile("1+*2", e)); }
