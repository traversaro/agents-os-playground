#include <boost/multi_index_container.hpp>
#include <boost/multi_index/ordered_index.hpp>
#include <boost/multi_index/hashed_index.hpp>
#include <boost/multi_index/member.hpp>
#include "check.h"
using namespace boost::multi_index; struct E { int id; std::string n; };
int main() { multi_index_container<E, indexed_by<ordered_unique<member<E, int, &E::id>>, hashed_non_unique<member<E, std::string, &E::n>>>> c; for (int i = 0; i < 100; i++) c.insert({(i * 37) % 100, i % 3 ? "x" : "y"}); CHECK(c.size() == 100 && !c.insert({5, "z"}).second); CHECK(c.get<1>().count("y") == 34); int p = 0; for (auto& e : c) CHECK(e.id == p++); c.get<1>().erase("x"); printf("%zu %d\n", c.size(), c.begin()->id); }
