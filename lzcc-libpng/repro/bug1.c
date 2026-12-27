#include <stdio.h>
struct S { int (*cb)(int); struct S *self; };
void init(struct S *); int check(struct S *);
int main(void) {
    struct S s = {0};
    init(&s);
    printf("same object: %d\n", check(&s));
}
