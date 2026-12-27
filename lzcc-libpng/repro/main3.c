#include <stdio.h>
void f(const unsigned char *, unsigned char *);
void sink(int a, int b, int c, int d, int e, int f, int g, int h, int i) { printf("%d %d %d %d %d %d %d %d %d\n", a, b, c, d, e, f, g, h, i); }
int main(void) { unsigned char b[9] = {10, 11, 12, 13, 14, 15, 16, 17, 4}, o; f(b, &o); }
