#include <mbedtls/md.h>
#include <mbedtls/version.h>
#include "check.h"
int main(void) { unsigned char o[64]; const mbedtls_md_info_t* i = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256); CHECK(i); CHECK(!mbedtls_md(i, (const unsigned char*)"abc", 3, o)); for (int k = 0; k < 32; k++) printf("%02x", o[k]); puts(""); CHECK(o[0] == 0xba && o[31] == 0xad); CHECK(!mbedtls_md_hmac(i, (const unsigned char*)"key", 3, (const unsigned char*)"The quick brown fox jumps over the lazy dog", 43, o)); CHECK(o[0] == 0xf7 && o[1] == 0xbc && o[31] == 0xd8); i = mbedtls_md_info_from_type(MBEDTLS_MD_SHA512); CHECK(!mbedtls_md(i, (const unsigned char*)"abc", 3, o) && o[0] == 0xdd && o[63] == 0x9f); }
