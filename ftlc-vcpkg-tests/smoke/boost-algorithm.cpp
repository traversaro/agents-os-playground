#include <boost/algorithm/string.hpp>
#include <boost/algorithm/searching/boyer_moore.hpp>
#include <vector>
#include "check.h"
int main() { std::string s = " Hello, big  World "; boost::trim(s); std::vector<std::string> v; boost::split(v, s, boost::is_any_of(", "), boost::token_compress_on); CHECK(v.size() == 3); puts(boost::join(v, "|").c_str()); puts(boost::to_upper_copy(s).c_str()); CHECK(boost::iends_with(s, "WORLD")); boost::replace_all(s, "l", "L"); puts(s.c_str()); }
