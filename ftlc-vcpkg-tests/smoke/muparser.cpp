#include <muParser.h>
#include "check.h"
int main() { mu::Parser p; double x = 2; p.DefineVar(_T("x"), &x); p.DefineFun(_T("tw"), [](double a) -> double { return a * 2; }); const char* e[] = {"x^3+sin(0)*4", "tw(x)+max(1,5,3)", "x>1 ? 10 : 20", "sqrt(2)*sqrt(2)", "-2^2"}; for (auto s : e) { p.SetExpr(s); printf("%s = %.10g\n", s, p.Eval()); } try { p.SetExpr("1+"); p.Eval(); return 1; } catch (mu::Parser::exception_type& x) { printf("error %d\n", (int)x.GetCode()); } }
