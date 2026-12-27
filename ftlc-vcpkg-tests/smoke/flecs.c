#include <flecs.h>
#include "check.h"
typedef struct { float x, y; } Pos; typedef struct { float x, y; } Vel; static void Move(ecs_iter_t* it) { Pos* p = ecs_field(it, Pos, 0); const Vel* v = ecs_field(it, Vel, 1); for (int i = 0; i < it->count; i++) { p[i].x += v[i].x; p[i].y += v[i].y; } }
int main(void) { ecs_world_t* w = ecs_init(); ECS_COMPONENT(w, Pos); ECS_COMPONENT(w, Vel); ECS_SYSTEM(w, Move, EcsOnUpdate, Pos, Vel); ecs_entity_t e = ecs_new(w); ecs_set(w, e, Pos, {1, 2}); ecs_set(w, e, Vel, {3, 4}); for (int i = 0; i < 5; i++) ecs_progress(w, 0); const Pos* p = ecs_get(w, e, Pos); CHECK(p->x == 16 && p->y == 22); ecs_entity_t c = ecs_new_w_pair(w, EcsChildOf, e); ecs_delete(w, e); CHECK(!ecs_is_alive(w, c)); ecs_fini(w); puts("ok"); }
