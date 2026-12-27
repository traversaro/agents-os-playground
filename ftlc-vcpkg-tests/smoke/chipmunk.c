#include <chipmunk/chipmunk.h>
#include "check.h"
int main(void) { cpSpace* s = cpSpaceNew(); cpSpaceSetGravity(s, cpv(0, -100)); cpShape* g = cpSegmentShapeNew(cpSpaceGetStaticBody(s), cpv(-50, 0), cpv(50, 0), 0); cpShapeSetFriction(g, 1); cpSpaceAddShape(s, g); cpBody* b = cpSpaceAddBody(s, cpBodyNew(1, cpMomentForCircle(1, 0, 5, cpvzero))); cpBodySetPosition(b, cpv(0, 40)); cpSpaceAddShape(s, cpCircleShapeNew(b, 5, cpvzero)); for (int i = 0; i < 300; i++) cpSpaceStep(s, 1. / 60); cpVect p = cpBodyGetPosition(b); CHECK(p.y > 4.7 && p.y < 5.1); printf("%.1f\n", p.y); }
