#include <uthash.h>
#include <utlist.h>
#include "check.h"
struct N { int k; int v; UT_hash_handle hh; }; static int cmp(struct N* a, struct N* b) { return a->k - b->k; }
int main(void) { struct N *h = 0, *n, *t; for (int i = 0; i < 1000; i++) { n = malloc(sizeof *n); n->k = i * 7919 % 1000; n->v = i; HASH_ADD_INT(h, k, n); } CHECK(HASH_COUNT(h) == 1000); int q = 919; HASH_FIND_INT(h, &q, n); CHECK(n && n->v == 1); HASH_SORT(h, cmp); int i = 0; HASH_ITER(hh, h, n, t) { CHECK(n->k == i++); HASH_DEL(h, n); } CHECK(!h); puts("ok"); }
