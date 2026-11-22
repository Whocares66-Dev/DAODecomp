#include <xmmintrin.h>
#include <math.h>
#include "MovementPath.h"  // verified class header (tools/adopt.py)

class CCCreature {
public:
    MovementPath* Movement();
    char pad0[0x120];
    __m128 pos;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    static int __stdcall CreatureContactTest(MovementPath* mover, const float* position, unsigned int id, float x, float y, float radius, int distanceMode, int discMode, unsigned int* outId);
};

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

// FUNCTION: 0x0073D570
int __stdcall CCArea::CreatureContactTest(MovementPath* mover, const float* position, unsigned int id, float x, float y, float radius, int distanceMode, int discMode, unsigned int* outId)
{
    if (distanceMode != 0) {
        Vec4 c;
        c.x = x;
        c.y = y;
        c.z = 0.0f;
        Vec4 d;
        *(__m128*)&d = _mm_sub_ps(_mm_load_ps(position), *(__m128*)&c);
        float dx = d.x;
        float dy = d.y;
        float dz = d.z;
        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
        if (dist > radius) {
        } else {
            goto yes;
        }
    }
    if (outId != 0) {
        *outId = id;
    }
    if (discMode == 1 && mover != 0) {
        unsigned int moverId = mover->targetId;
        CClientExoApp* app = g_clientExoApp;
        CCCreature* a = app->GetCreatureById(moverId);
        CCCreature* b = g_clientExoApp->GetCreatureById(id);
        if (a != 0 && b != 0) {
            float sumY = a->Movement()->parameters->radius;
            sumY = b->Movement()->parameters->radius + sumY;
            __m128 d = _mm_sub_ps(a->pos, b->pos);
            float dx = d.m128_f32[0];
            float dy = d.m128_f32[1];
            float dz = 0.0f;
            float sq = dy * dy + dx * dx + dz * dz;
            if (sq < (float)(sumY * sumY)) {
                goto yes;
            }
        }
    }
    return 0;
yes:
    return 1;
}

