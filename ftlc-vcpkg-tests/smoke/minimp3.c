#define MINIMP3_IMPLEMENTATION
#if __has_include(<minimp3/minimp3.h>)
#include <minimp3/minimp3.h>
#else
#include <minimp3.h>
#endif
#include "check.h"
int main(void) { /* a silent 128 kbit/s, 44.1 kHz layer III frame, repeated */ static unsigned char f[417 * 8]; for (int i = 0; i < 8; i++) { f[417 * i] = 0xff; f[417 * i + 1] = 0xfb; f[417 * i + 2] = 0x90; f[417 * i + 3] = 0; } mp3dec_t d; mp3dec_init(&d); short p[MINIMP3_MAX_SAMPLES_PER_FRAME]; mp3dec_frame_info_t i; int n = 0, at = 0, s; while (at < (int)sizeof f && (s = mp3dec_decode_frame(&d, f + at, sizeof f - at, p, &i), i.frame_bytes)) { at += i.frame_bytes; if (s) { n++; for (int k = 0; k < s * i.channels; k++) CHECK(!p[k]); } } printf("%d frames %d Hz %d ch\n", n, i.hz, i.channels); CHECK(n >= 7); }
