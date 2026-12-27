#include <tidy.h>
#include <tidybuffio.h>
#include "check.h"
int main(void) { TidyDoc d = tidyCreate(); TidyBuffer o = {0}, e = {0}; tidyOptSetBool(d, TidyXhtmlOut, yes); tidyOptSetBool(d, TidyMark, no); tidySetErrorBuffer(d, &e); CHECK(tidyParseString(d, "<title>T</title><p>one<b>two<ul><li>x") >= 0 && tidyCleanAndRepair(d) >= 0 && tidySaveBuffer(d, &o) >= 0); puts((char*)o.bp); CHECK(tidyWarningCount(d) > 0); }
