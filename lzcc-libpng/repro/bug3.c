void sink(int, int, int, int, int, int, int, int, int);
void f(const unsigned char *b, unsigned char *out) {
    int a0 = b[0], a1 = b[1], a2 = b[2], a3 = b[3], a4 = b[4], a5 = b[5], a6 = b[6], a7 = b[7];
    switch (b[8]) {
        default: *out = 1; break;
        case 2: *out = 3; break;
        case 3: *out = 5; break;
        case 4: *out = 2; break;
        case 5: *out = 9; break;
        case 6: *out = 4; break;
    }
    sink(a0, a1, a2, a3, a4, a5, a6, a7, *out);
}
