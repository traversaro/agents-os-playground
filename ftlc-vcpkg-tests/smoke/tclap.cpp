#include <tclap/CmdLine.h>
#include "check.h"
int main() { TCLAP::CmdLine c("m", ' ', "1", false); c.setExceptionHandling(false); TCLAP::ValueArg<int> n("n", "num", "d", true, 0, "int", c); TCLAP::SwitchArg s("s", "sw", "d", c); TCLAP::MultiArg<std::string> m("m", "mu", "d", false, "s", c); std::vector<std::string> a{"p", "-n", "7", "-s", "-m", "a", "-m", "b"}; c.parse(a); CHECK(n.getValue() == 7 && s.getValue() && m.getValue().size() == 2); c.reset(); std::vector<std::string> b{"p", "-n", "x"}; try { c.parse(b); return 1; } catch (TCLAP::ArgException& e) { puts(e.error().c_str()); } }
