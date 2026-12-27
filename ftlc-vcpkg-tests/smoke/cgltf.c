#define CGLTF_IMPLEMENTATION
#include <cgltf.h>
#include "check.h"
int main(void) { const char* s = "{\"asset\":{\"version\":\"2.0\"},\"nodes\":[{\"name\":\"n0\",\"children\":[1],\"translation\":[1,2,3]},{\"name\":\"n1\",\"scale\":[2,2,2]}],\"scenes\":[{\"nodes\":[0]}]}"; cgltf_options o; memset(&o, 0, sizeof o); cgltf_data* d; CHECK(cgltf_parse(&o, s, strlen(s), &d) == cgltf_result_success); CHECK(d->nodes_count == 2 && d->nodes[1].parent == d->nodes); float m[16]; cgltf_node_transform_world(d->nodes + 1, m); printf("%g %g %g %g\n", m[0], m[12], m[13], m[14]); cgltf_free(d); CHECK(cgltf_parse(&o, "{", 1, &d) != cgltf_result_success); }
