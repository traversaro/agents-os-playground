#include <sqlite3.h>
#include "check.h"
static int row(void* p, int n, char** v, char** c) { for (int i = 0; i < n; i++) printf("%s%s", i ? "|" : "", v[i] ? v[i] : "NULL"); puts(""); return 0; }
static void sq(sqlite3_context* c, int n, sqlite3_value** v) { double x = sqlite3_value_double(v[0]); sqlite3_result_double(c, x * x); }
int main(void) { sqlite3* db; CHECK(sqlite3_open(":memory:", &db) == SQLITE_OK); char* e = 0;
  sqlite3_create_function(db, "sq", 1, SQLITE_UTF8, 0, sq, 0, 0);
#define Q(s) do { int r = sqlite3_exec(db, s, row, 0, &e); if (r) { printf("%s: %s\n", s, e); return 1; } } while (0)
  Q("create table t(id integer primary key, g text, v real); create index i on t(g)");
  Q("begin; with recursive n(x) as (select 1 union all select x+1 from n where x<5000) insert into t select x, 'g'||(x%7), x*0.5 from n; commit");
  Q("select g, count(*), sum(v), round(avg(sq(v)),3) from t group by g order by 1"); Q("select a.id from t a join t b on a.id=b.id+4990 where b.v<3 order by 1 desc limit 3");
  Q("select id, sum(v) over (order by id rows 2 preceding) from t limit 4"); Q("select json_extract('{\"a\":[1,2,{\"b\":7}]}','$.a[2].b'), upper('abc'), printf('%05.2f',3.14159), date('2026-12-27','+5 days')");
  Q("delete from t where id%2; vacuum; pragma integrity_check"); Q("select count(*), min(id), max(id) from t"); CHECK(sqlite3_exec(db, "select nope", 0, 0, 0) == SQLITE_ERROR); CHECK(sqlite3_close(db) == SQLITE_OK); }
