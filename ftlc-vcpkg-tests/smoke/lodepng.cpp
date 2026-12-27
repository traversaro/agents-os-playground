// without: lodepng-c
#include <lodepng.h>
#include "check.h"
int main() { unsigned w = 50, h = 40; std::vector<unsigned char> in(w * h * 4), png, out; fill(in.data(), in.size()); CHECK(!lodepng::encode(png, in, w, h)); unsigned W, H; CHECK(!lodepng::decode(out, W, H, png)); CHECK(W == w && H == h && in == out); png[70] ^= 1; CHECK(lodepng::decode(out, W, H, png)); printf("%zu %s\n", png.size(), lodepng_error_text(57)); }
