#include <pystring/pystring.h>
#include "check.h"
int main() { std::vector<std::string> v; pystring::split("a,b,,c", v, ","); CHECK(v.size() == 4); puts(pystring::join("-", v).c_str()); puts(pystring::title("hello big world").c_str()); puts(pystring::strip("  x ").c_str()); puts(pystring::replace("aXbX", "X", "yy").c_str()); puts(pystring::zfill("-42", 6).c_str()); CHECK(pystring::count("banana", "an") == 2 && pystring::rfind("banana", "an") == 3); puts(pystring::os::path::normpath("/a/./b/../c").c_str()); }
