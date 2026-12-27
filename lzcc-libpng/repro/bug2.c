struct S { int (*cb)(int); };
static int twice(int x) { return 2 * x; }
void fill(struct S *s) { s->cb = twice; }
