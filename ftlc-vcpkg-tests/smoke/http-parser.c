#include <http_parser.h>
#include "check.h"
static int u(http_parser* p, const char* a, size_t n) { printf("%.*s\n", (int)n, a); return 0; }
int main(void) { http_parser_settings s; http_parser_settings_init(&s); s.on_header_field = s.on_header_value = s.on_body = u; http_parser p; http_parser_init(&p, HTTP_RESPONSE); const char* r = "HTTP/1.1 206 Partial\r\nA: b\r\nContent-Length: 4\r\n\r\nbody"; CHECK(http_parser_execute(&p, &s, r, strlen(r)) == strlen(r) && p.status_code == 206); struct http_parser_url v; http_parser_url_init(&v); CHECK(!http_parser_parse_url("http://h:81/p?q#f", 17, 0, &v) && v.port == 81); CHECK(http_parser_parse_url("ht!tp:/x", 8, 0, &v)); }
