// Built by FTLC; calls the native library through import_module/import_name.
#include <stdio.h>
#define IMP(n) __attribute__((import_module(NATIVE_LIB), import_name(#n)))
typedef struct { char c; double x, y, z; int n; } Rec;
IMP(native_add) int native_add(int, int);
IMP(native_mix) double native_mix(int, double, float, long long, double, int);
IMP(native_scale) void native_scale(Rec*, double);
IMP(native_apply) int native_apply(void*, int);
IMP(native_sizeof_long) int native_sizeof_long(void);
__attribute__((export_name("ftlc_twice"))) int ftlc_twice(int x) { return 2 * x; }
#ifdef TEST_WIN
__attribute__((import_module("KERNEL32.dll"), import_name("GetModuleHandleA"))) void* GetModuleHandleA(const char*);
__attribute__((import_module("KERNEL32.dll"), import_name("GetProcAddress"))) void* GetProcAddress(void*, const char*);
static void* self(const char* n) { return GetProcAddress(GetModuleHandleA(0), n); }
#else
__attribute__((import_module("/usr/lib/libSystem.B.dylib"), import_name("dlsym"))) void* host_dlsym(void*, const char*);
static void* self(const char* n) { return host_dlsym((void*)-2, n); }
#endif
int main(void) {
  Rec r = {1, 1, 2, 3, 0};
  native_scale(&r, 2);
  printf("add=%d (5)\nmix=%g (321)\n", native_add(2, 3), native_mix(1, 2, 3, 4, 5, 6));
  printf("scale=%g,%g,%g (2,4,6) sizeof(Rec): native=%d ftlc=%d\n", r.x, r.y, r.z, r.n, (int)sizeof(Rec));
  printf("sizeof(long): native=%d ftlc=%d\n", native_sizeof_long(), (int)sizeof(long));
  fflush(stdout);
  void* p = self("ftlc_twice");
  printf("exported address found: %s\n", p ? "yes" : "no");
  fflush(stdout);
  if (p) printf("callback=%d (9)\n", native_apply(p, 4));
}
