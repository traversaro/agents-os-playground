#include <boost/regex.hpp>
#include "check.h"
int main() { boost::regex r("(\\w+)@(\\w+)\\.com"); std::string s = "bob@ex.com, al@test.com"; for (boost::sregex_iterator i(s.begin(), s.end(), r), e; i != e; ++i) printf("%s at %s\n", (*i)[1].str().c_str(), (*i)[2].str().c_str()); puts(boost::regex_replace(s, r, "<$2>").c_str()); CHECK(boost::regex_match("aXbX", boost::regex("(?:a(?=X)X|b\\S)+"))); try { boost::regex b("(a"); return 1; } catch (boost::regex_error& e) { puts("bad regex"); } }
