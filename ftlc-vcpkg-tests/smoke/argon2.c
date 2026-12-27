#include <argon2.h>
#include "check.h"
int main(void) { unsigned char h[32]; const char* s = "somesaltsomesalt"; argon2_type t[] = {Argon2_d, Argon2_i, Argon2_id}; for (int i = 0; i < 3; i++) { char e[200]; CHECK(argon2_hash(2, 1024, 2, "password", 8, s, 16, h, 32, e, 200, t[i], ARGON2_VERSION_13) == ARGON2_OK); puts(e); CHECK(argon2_verify(e, "password", 8, t[i]) == ARGON2_OK && argon2_verify(e, "passwore", 8, t[i]) == ARGON2_VERIFY_MISMATCH); } }
