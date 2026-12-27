#include <picohttpparser.h>
#include "check.h"
int main(void) { const char *r = "GET /p HTTP/1.1\r\nHost: ex\r\nCookie: a=b\r\n\r\n", *m, *p; size_t ml, pl, n = 10; int v; struct phr_header h[10]; int k = phr_parse_request(r, strlen(r), &m, &ml, &p, &pl, &v, h, &n, 0); CHECK(k == (int)strlen(r) && n == 2 && v == 1); printf("%.*s %.*s %.*s\n", (int)ml, m, (int)pl, p, (int)h[1].value_len, h[1].value); n = 10; CHECK(phr_parse_request(r, 20, &m, &ml, &p, &pl, &v, h, &n, 0) == -2); CHECK(phr_parse_request("G\0T / HTTP/1.1\r\n\r\n", 18, &m, &ml, &p, &pl, &v, h, &n, 0) == -1); }
