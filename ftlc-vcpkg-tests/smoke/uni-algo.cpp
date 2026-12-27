#include <uni_algo/all.h>
#include "check.h"
int main() { std::string s = "Stra\xc3\x9f" "e \xce\xa3\xce\x91\xce\xa3"; puts(una::cases::to_uppercase_utf8(s).c_str()); puts(una::cases::to_lowercase_utf8(s).c_str()); CHECK(una::norm::to_nfd_utf8("\xc3\xa9") == "e\xcc\x81" && una::norm::to_nfc_utf8("e\xcc\x81") == "\xc3\xa9"); CHECK(una::is_valid_utf8("\xc3\xa9") && !una::is_valid_utf8("\xff")); int n = 0; for (auto w : una::views::word_only::utf8(s)) n++; CHECK(n == 2); }
