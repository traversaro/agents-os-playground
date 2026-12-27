#include <capstone/capstone.h>
#include "check.h"
/* the port enables no architecture by default, so this can only check the core */
int main(void) { int a, b; cs_version(&a, &b); printf("%d.%d diet %d\n", a, b, cs_support(CS_SUPPORT_DIET)); csh h; cs_err e = cs_open(CS_ARCH_X86, CS_MODE_64, &h); CHECK(e == (cs_support(CS_ARCH_X86) ? CS_ERR_OK : CS_ERR_ARCH)); puts(cs_strerror(e)); CHECK(cs_open((cs_arch)99, 0, &h) == CS_ERR_ARCH); }
