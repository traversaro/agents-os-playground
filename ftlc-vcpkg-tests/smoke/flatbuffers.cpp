#include <flatbuffers/flexbuffers.h>
#include <flatbuffers/idl.h>
#include "check.h"
int main() { flexbuffers::Builder b; b.Map([&] { b.Vector("v", [&] { b.Int(-100); b.String("Fred"); b.Double(4.5); }); b.UInt("u", 100); }); b.Finish(); auto m = flexbuffers::GetRoot(b.GetBuffer()).AsMap(); CHECK(m["u"].AsInt32() == 100 && m["v"].AsVector()[1].AsString().str() == "Fred"); puts(flexbuffers::GetRoot(b.GetBuffer()).ToString().c_str()); flatbuffers::Parser p; if (!p.Parse("table M { hp:int=5; name:string; inv:[ubyte]; } root_type M; { hp: 80, name: \"Orc\", inv: [1,2,3] }")) { puts(p.error_.c_str()); return 1; } std::string s; p.opts.strict_json = true; flatbuffers::GenText(p, p.builder_.GetBufferPointer(), &s); puts(s.c_str()); CHECK(!p.Parse("{ hp: \"x\" , nope: 1 }")); }
