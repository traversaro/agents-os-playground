#include <squish.h>
#include <initializer_list>
#include "check.h"
int main() { unsigned char a[64 * 16], o[64 * 16]; for (int i = 0; i < 256; i++) { a[4*i] = i % 16 * 16; a[4*i+1] = i / 16 * 16; a[4*i+2] = 128; a[4*i+3] = 255; } for (int f : {squish::kDxt1, squish::kDxt3, squish::kDxt5}) { int n = squish::GetStorageRequirements(16, 16, f); unsigned char c[256]; squish::CompressImage(a, 16, 16, c, f); squish::DecompressImage(o, 16, 16, c, f); double e = 0; for (int i = 0; i < 1024; i++) e += (a[i] - o[i]) * (a[i] - o[i]); CHECK(e / 1024 < 400); printf("%d %.1f\n", n, e / 1024); } }
