#define MA_NO_DEVICE_IO
#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>
#include "check.h"
int main(void) { ma_waveform w; ma_waveform_config c = ma_waveform_config_init(ma_format_f32, 1, 48000, ma_waveform_type_sine, .5, 440); CHECK(!ma_waveform_init(&c, &w)); static float b[48000]; ma_uint64 n; ma_waveform_read_pcm_frames(&w, b, 48000, &n); double e = 0; for (int i = 0; i < 48000; i++) e += b[i] * b[i]; CHECK(n == 48000 && e / 48000 > .1249 && e / 48000 < .1251); static short s[96000]; ma_uint64 o = ma_convert_frames(s, 48000, ma_format_s16, 2, 24000, b, 48000, ma_format_f32, 1, 48000); printf("%llu\n", (unsigned long long)o); CHECK(o == 24000); }
