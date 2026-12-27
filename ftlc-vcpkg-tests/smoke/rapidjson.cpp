#include <rapidjson/document.h>
#include <rapidjson/prettywriter.h>
#include <rapidjson/error/en.h>
#include "check.h"
using namespace rapidjson;
int main() { Document d; d.Parse("{\"h\":\"w\",\"t\":true,\"n\":null,\"i\":123,\"pi\":3.1416,\"a\":[1,2,3]}"); CHECK(!d.HasParseError() && d["i"].GetInt() == 123); d["a"].PushBack(4, d.GetAllocator()); StringBuffer b; PrettyWriter<StringBuffer> w(b); d.Accept(w); puts(b.GetString()); d.Parse("{\"a\":[1,}"); CHECK(d.HasParseError()); printf("%zu %s\n", d.GetErrorOffset(), GetParseError_En(d.GetParseError())); }
