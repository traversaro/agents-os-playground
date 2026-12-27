#include <ebur128.h>
#include <math.h>
#include "check.h"
int main(void) { ebur128_state* s = ebur128_init(2, 48000, EBUR128_MODE_I | EBUR128_MODE_LRA | EBUR128_MODE_SAMPLE_PEAK); static float b[96000]; for (int i = 0; i < 48000; i++) b[2 * i] = b[2 * i + 1] = .0708f * sinf(2 * 3.14159265f * 1000 * i / 48000); for (int i = 0; i < 5; i++) CHECK(!ebur128_add_frames_float(s, b, 48000)); double l, p; ebur128_loudness_global(s, &l); ebur128_sample_peak(s, 0, &p); CHECK(fabs(l + 23) < .1 && fabs(p - .0708) < 1e-4); printf("%.2f\n", l); }
