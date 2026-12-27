#include <stdio.h>
struct S { int (*cb)(int); };
void fill(struct S *);
int main(void) {
    struct S s;
    fill(&s);
    printf("cb = %p\n", (void *)s.cb);
    fflush(stdout);
    printf("cb(21) = %d\n", s.cb(21));
}
