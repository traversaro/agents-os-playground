#include <png.h>
#include "check.h"
int main(void) {
  enum { W = 97, H = 61 }; static unsigned char in[W * H * 4], out[W * H * 4]; fill(in, sizeof in);
  png_image im; memset(&im, 0, sizeof im); im.version = PNG_IMAGE_VERSION; im.width = W; im.height = H; im.format = PNG_FORMAT_RGBA;
  png_alloc_size_t n = 0; CHECK(png_image_write_to_memory(&im, NULL, &n, 0, in, 0, NULL));
  unsigned char* buf = (unsigned char*)malloc(n); CHECK(png_image_write_to_memory(&im, buf, &n, 0, in, 0, NULL));
  CHECK(!png_sig_cmp(buf, 0, 8));
  png_image rd; memset(&rd, 0, sizeof rd); rd.version = PNG_IMAGE_VERSION; CHECK(png_image_begin_read_from_memory(&rd, buf, n));
  CHECK(rd.width == W && rd.height == H); rd.format = PNG_FORMAT_RGBA; CHECK(png_image_finish_read(&rd, NULL, out, 0, NULL));
  CHECK(!memcmp(in, out, sizeof in)); buf[60] ^= 1; memset(&rd, 0, sizeof rd); rd.version = PNG_IMAGE_VERSION;
  int bad = !png_image_begin_read_from_memory(&rd, buf, n); if (!bad) { rd.format = PNG_FORMAT_RGBA; bad = !png_image_finish_read(&rd, NULL, out, 0, NULL); }
  CHECK(bad); printf("png ok %s\n", PNG_LIBPNG_VER_STRING); }
