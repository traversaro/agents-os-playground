// Built by the platform's own compiler into a shared library.
#ifdef _WIN32
#define API __declspec(dllexport)
#else
#define API __attribute__((visibility("default")))
#endif
typedef struct { char c; double x, y, z; int n; } Rec;
API int native_add(int a, int b) { return a + b; }
API double native_mix(int a, double b, float c, long long d, double e, int f) { return a + b*2 + c*4 + d*8 + e*16 + f*32; }
API void native_scale(Rec* r, double k) { r->x *= k; r->y *= k; r->z *= k; r->n = (int)sizeof(Rec); }
API int native_apply(int (*f)(int), int x) { return f(x) + 1; }
API int native_sizeof_long(void) { return (int)sizeof(long); }
