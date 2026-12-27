#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { printf("CHECK failed, line %d: %s\n", __LINE__, #x); exit(1); } } while (0)
static unsigned fnv(const void* p, size_t n) { const unsigned char* c = (const unsigned char*)p; unsigned h = 2166136261u; while (n--) h = (h ^ *c++) * 16777619u; return h; }
/* compressible but not trivial test data */
static void fill(unsigned char* b, size_t n) { unsigned s = 12345; for (size_t i = 0; i < n; i++) { s = s * 1103515245u + 12345u; b[i] = (i / 64) % 3 ? "the quick brown fox "[i % 20] : (unsigned char)(s >> 16); } }
