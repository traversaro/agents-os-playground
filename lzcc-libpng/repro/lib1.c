struct S { int (*cb)(int); struct S *self; };
void init(struct S *s) { s->self = s; }
int check(struct S *s) { return s->self == s; }
