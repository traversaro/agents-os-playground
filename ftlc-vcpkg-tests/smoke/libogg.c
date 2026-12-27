#include <ogg/ogg.h>
#include "check.h"
int main(void) { ogg_stream_state o, i; ogg_sync_state y; ogg_page g; ogg_packet p; ogg_stream_init(&o, 7); ogg_stream_init(&i, 7); ogg_sync_init(&y); static unsigned char b[9000]; fill(b, sizeof b); int got = 0, pages = 0;
  for (int k = 0; k < 20; k++) { memset(&p, 0, sizeof p); p.packet = b + k; p.bytes = 100 + 400 * k; p.b_o_s = !k; p.e_o_s = k == 19; p.granulepos = k; p.packetno = k; CHECK(!ogg_stream_packetin(&o, &p));
    while (k == 19 ? ogg_stream_flush(&o, &g) : ogg_stream_pageout(&o, &g)) { char* s = ogg_sync_buffer(&y, g.header_len + g.body_len); memcpy(s, g.header, g.header_len); memcpy(s + g.header_len, g.body, g.body_len); ogg_sync_wrote(&y, g.header_len + g.body_len); } }
  while (ogg_sync_pageout(&y, &g) == 1) { pages++; CHECK(!ogg_stream_pagein(&i, &g)); while (ogg_stream_packetout(&i, &p) == 1) { CHECK(p.bytes == 100 + 400 * got && !memcmp(p.packet, b + got, p.bytes)); got++; } } CHECK(got == 20); printf("packets %d pages %d\n", got, pages); }
