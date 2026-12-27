#if __has_include(<tiny-aes-c/aes.h>)
#include <tiny-aes-c/aes.h>
#else
#include <aes.h>
#endif
#include "check.h"
int main(void) { uint8_t k[32], i[16] = {0}, b[64], o[64]; for (int j = 0; j < 32; j++) k[j] = j; fill(o, 64); memcpy(b, o, 64); struct AES_ctx c; AES_init_ctx_iv(&c, k, i); AES_CBC_encrypt_buffer(&c, b, 64); CHECK(memcmp(b, o, 64)); printf("%08x\n", fnv(b, 64)); AES_init_ctx_iv(&c, k, i); AES_CBC_decrypt_buffer(&c, b, 64); CHECK(!memcmp(b, o, 64)); }
