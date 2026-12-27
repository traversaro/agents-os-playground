#include <picosha2.h>
#include "check.h"
int main() { std::string h; picosha2::hash256_hex_string(std::string("abc"), h); CHECK(h == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"); picosha2::hash256_hex_string(std::string(1000, 'a'), h); puts(h.c_str()); }
