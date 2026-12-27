#include <libstemmer.h>
#include "check.h"
int main(void) { const char* w[][2] = {{"english", "running"}, {"english", "generalizations"}, {"italian", "abbandonata"}, {"german", "aufeinanderfolgenden"}, {"french", "continuellement"}}; for (int i = 0; i < 5; i++) { struct sb_stemmer* s = sb_stemmer_new(w[i][0], 0); CHECK(s); puts((const char*)sb_stemmer_stem(s, (const sb_symbol*)w[i][1], strlen(w[i][1]))); sb_stemmer_delete(s); } CHECK(!sb_stemmer_new("klingon", 0)); }
