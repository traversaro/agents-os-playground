#include <boost/format.hpp>
#include "check.h"
int main() { puts((boost::format("%2% %1$05d %3$.3f %|4$=9|") % 42 % "s" % 3.14159 % "mid").str().c_str()); try { (boost::format("%1% %2%") % 1).str(); return 1; } catch (boost::io::format_error& e) { puts(e.what()); } }
