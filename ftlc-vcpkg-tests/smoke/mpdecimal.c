#include <mpdecimal.h>
#include "check.h"
int main(void) { mpd_context_t c; mpd_init(&c, 60); c.traps = 0; mpd_t *a = mpd_new(&c), *b = mpd_new(&c), *r = mpd_new(&c); mpd_set_string(a, "2", &c); mpd_sqrt(r, a, &c); puts(mpd_to_sci(r, 1)); mpd_set_string(b, "0.1", &c); mpd_mul(r, b, b, &c); puts(mpd_to_sci(r, 1)); mpd_set_string(a, "1234567890123456789", &c); mpd_set_i32(b, 3, &c); mpd_div(r, a, b, &c); mpd_set_i32(b, 5, &c); mpd_pow(r, r, b, &c); puts(mpd_to_sci(r, 1)); }
