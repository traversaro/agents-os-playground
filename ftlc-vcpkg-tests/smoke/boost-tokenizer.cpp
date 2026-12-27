#include <boost/tokenizer.hpp>
#include <string>
#include "check.h"
int main() { std::string s = "a,\"b,c\",,d\\,e"; boost::tokenizer<boost::escaped_list_separator<char>> t(s); int n = 0; for (auto& x : t) { n++; printf("[%s]", x.c_str()); } puts(""); CHECK(n == 4); }
