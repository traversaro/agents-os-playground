#include <expat.h>
#include "check.h"
static int depth; static void st(void* u, const char* n, const char** a) { printf("%*s<%s", depth++ * 2, "", n); for (; *a; a += 2) printf(" %s=%s", a[0], a[1]); puts(">"); }
static void en(void* u, const char* n) { depth--; } static void ch(void* u, const char* s, int n) { *(int*)u += n; }
int main(void) { const char* x = "<?xml version='1.0'?><!DOCTYPE r [<!ENTITY e 'ent&#233;'>]><r a='1' b=\"&lt;2\"><c>text &e; \xc3\xa9</c><d/><![CDATA[<raw>]]></r>"; int n = 0;
  XML_Parser p = XML_ParserCreate(NULL); XML_SetUserData(p, &n); XML_SetElementHandler(p, st, en); XML_SetCharacterDataHandler(p, ch); for (const char* c = x; *c; c++) CHECK(XML_Parse(p, c, 1, 0) == XML_STATUS_OK); CHECK(XML_Parse(p, "", 0, 1) == XML_STATUS_OK); CHECK(!depth); printf("chars %d\n", n); XML_ParserFree(p);
  p = XML_ParserCreate(NULL); CHECK(XML_Parse(p, "<a><b></a>", 10, 1) == XML_STATUS_ERROR); printf("%s\n", XML_ErrorString(XML_GetErrorCode(p))); XML_ParserFree(p); }
