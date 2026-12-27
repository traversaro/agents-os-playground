#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_io.hpp>
#include <boost/uuid/string_generator.hpp>
#include <boost/uuid/name_generator_sha1.hpp>
#include "check.h"
int main() { auto u = boost::uuids::string_generator()("6ba7b810-9dad-11d1-80b4-00c04fd430c8"); auto n = boost::uuids::name_generator_sha1(u)("www.example.com"); auto s = boost::uuids::to_string(n); CHECK(s == "2ed6657d-e927-568b-95e1-2665a8aea6a2"); puts(s.c_str()); }
