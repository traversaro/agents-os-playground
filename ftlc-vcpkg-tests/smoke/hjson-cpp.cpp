// include: hjson
#include <hjson.h>
#include "check.h"
int main() { auto r = Hjson::Unmarshal("{\n # c\n rate: 1000\n key: some text\n l: [\n a\n b\n ]\n m:\n '''\n x\n y\n '''\n}"); CHECK(r["rate"] == 1000 && r["l"].size() == 2); r["new"] = 2.5; puts(Hjson::Marshal(r).c_str()); puts(Hjson::MarshalJson(r).c_str()); try { Hjson::Unmarshal("{a: [1, 2"); return 1; } catch (const Hjson::syntax_error& e) { puts("bad"); } }
