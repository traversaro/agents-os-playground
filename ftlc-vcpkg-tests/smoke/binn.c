// include: binn
#include <stddef.h>
#include <stdlib.h>
#include <binn.h>
#include "check.h"
int main(void) { binn* o = binn_object(); binn_object_set_int32(o, "id", 123); binn_object_set_str(o, "n", "bob"); binn_object_set_double(o, "p", 2.5); binn* l = binn_list(); for (int i = 0; i < 300; i++) binn_list_add_int32(l, i * i); binn_object_set_list(o, "l", l); void* b = binn_ptr(o); int n = binn_size(o); CHECK(binn_object_int32(b, "id") == 123 && !strcmp(binn_object_str(b, "n"), "bob") && binn_object_double(b, "p") == 2.5 && binn_list_int32(binn_object_list(b, "l"), 300) == 299 * 299); printf("%d %08x\n", n, fnv(b, n)); }
