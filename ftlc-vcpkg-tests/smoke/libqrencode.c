#include <qrencode.h>
#include "check.h"
int main(void) { QRcode* q = QRcode_encodeString("https://example.org/?x=1", 0, QR_ECLEVEL_M, QR_MODE_8, 1); CHECK(q); for (int y = 0; y < q->width; y++) { for (int x = 0; x < q->width; x++) putchar(q->data[y * q->width + x] & 1 ? '#' : '.'); puts(""); } }
