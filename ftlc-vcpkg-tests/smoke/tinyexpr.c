#include <tinyexpr.h>
#include <math.h>
#include "check.h"
int main(void) { double x = 3; te_variable v[] = {{"x", &x}}; int e; te_expr* n = te_compile("sqrt(x^2+4^2)*2", v, 1, &e); CHECK(n && te_eval(n) == 10); x = 0; CHECK(te_eval(n) == 8); printf("%.10f\n", te_interp("sin(pi/6)+exp(1)-fac(5)/ncr(6,2)", 0)); CHECK(isnan(te_interp("1+*", &e)) && e); }
