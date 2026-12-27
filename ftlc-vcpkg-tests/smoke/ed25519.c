#if __has_include(<ed25519/ed25519.h>)
#include <ed25519/ed25519.h>
#else
#include <ed25519.h>
#endif
#include "check.h"
int main(void) { unsigned char s[32], p[32], k[64], g[64]; for (int i = 0; i < 32; i++) s[i] = i; ed25519_create_keypair(p, k, s); for (int i = 0; i < 32; i++) printf("%02x", p[i]); puts(""); CHECK(p[0] == 0x03 && p[1] == 0xa1); ed25519_sign(g, (const unsigned char*)"msg", 3, p, k); CHECK(ed25519_verify(g, (const unsigned char*)"msg", 3, p) && !ed25519_verify(g, (const unsigned char*)"msh", 3, p)); }
