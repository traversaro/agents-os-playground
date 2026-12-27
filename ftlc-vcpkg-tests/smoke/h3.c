#include <h3/h3api.h>
#include <math.h>
#include "check.h"
int main(void) { LatLng g = {degsToRads(44.4056), degsToRads(8.9463)}; for (int r = 0; r < 16; r += 5) { H3Index h; CHECK(!latLngToCell(&g, r, &h)); LatLng c; CHECK(!cellToLatLng(h, &c)); H3Index b; CHECK(!latLngToCell(&c, r, &b) && b == h && isValidCell(h)); printf("%d %llx\n", r, (unsigned long long)h); } H3Index h; latLngToCell(&g, 9, &h); int64_t n; maxGridDiskSize(3, &n); CHECK(n == 37); H3Index d[37]; CHECK(!gridDisk(h, 3, d)); int64_t t; CHECK(!gridDistance(h, d[36], &t) && t <= 3); }
