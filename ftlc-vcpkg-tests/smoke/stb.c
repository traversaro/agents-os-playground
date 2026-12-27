#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_RESIZE_IMPLEMENTATION
#include <stb_image.h>
#include <stb_image_write.h>
#include <stb_image_resize2.h>
#include "check.h"
int main(void) { static unsigned char a[60 * 40 * 3]; fill(a, sizeof a); int n, w, h, c; unsigned char* p = stbi_write_png_to_mem(a, 180, 60, 40, 3, &n); CHECK(p); unsigned char* d = stbi_load_from_memory(p, n, &w, &h, &c, 0); CHECK(d && w == 60 && h == 40 && c == 3 && !memcmp(a, d, sizeof a)); printf("%d %08x\n", n, fnv(p, n)); for (int i = 0; i < 7200; i++) a[i] = i / 180 * 5; d = stbir_resize_uint8_linear(a, 60, 40, 0, 0, 30, 20, 0, STBIR_RGB); CHECK(d); printf("%d %d\n", d[0], d[30 * 10 * 3]); CHECK(!stbi_load_from_memory(p, 20, &w, &h, &c, 0)); }
