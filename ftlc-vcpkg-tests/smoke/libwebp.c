#include <webp/encode.h>
#include <webp/decode.h>
#include "check.h"
int main(void) { enum { W = 80, H = 60 }; static unsigned char in[W * H * 4]; for (int i = 0; i < W * H; i++) { in[4*i] = i % W * 3; in[4*i+1] = i / W * 4; in[4*i+2] = (i * 7) & 255; in[4*i+3] = 255; }
  unsigned char* o = 0; size_t n = WebPEncodeLosslessRGBA(in, W, H, W * 4, &o); CHECK(n); int w, h; unsigned char* d = WebPDecodeRGBA(o, n, &w, &h); CHECK(d && w == W && h == H && !memcmp(d, in, sizeof in)); printf("lossless %zu %08x\n", n, fnv(o, n)); WebPFree(d); WebPFree(o);
  n = WebPEncodeRGBA(in, W, H, W * 4, 75, &o); CHECK(n); d = WebPDecodeRGBA(o, n, &w, &h); CHECK(d); double e = 0; for (int i = 0; i < W * H * 4; i++) { double x = d[i] - in[i]; e += x * x; } printf("lossy %zu mse %.2f\n", n, e / (W * H * 4)); }
