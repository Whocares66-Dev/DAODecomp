// Candidate for 0x00764020 PlayerSteering::MoveToPoint. Check: python tools/daocheck.py <this file>

#include <windows.h>
#include <xmmintrin.h>
#include <math.h>

class CCCreature;
class CCParty;
class CCArea;
class CCModule;
class CClientExoApp;

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
}

struct CCMovement {
    int pad0[0xc];
    Math::Vector4f vec;
};

DWORD FUN_0041E870();

class CCParty {
public:
    void MoveGroupTo(float* point, bool run);
};

class CCCreature {
public:
    CCParty* GetParty();
    CCMovement* Movement();
};

class CCArea {
public:
};

class CCModule {
public:
    CCArea* CurrentArea();
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

__declspec(align(16)) struct Vec4a {
    float x;
    float y;
    float z;
    float w;
};

class PlayerSteering {
public:
    CCCreature* creature;
    int pad4[(0x40 - 4) / 4];
    Math::Vector4f lastMovePoint;
    unsigned int lastMoveTick;

    bool MoveToPoint(Math::Vector4f* position, int unused);
};

// FUNCTION: 0x00764020
bool PlayerSteering::MoveToPoint(Math::Vector4f* position, int unused)
{
    Vec4a v;
    _mm_store_ps((float*)&v, _mm_sub_ps(*(__m128*)&lastMovePoint, *(__m128*)position));
    DWORD now = FUN_0041E870();
    float zero = 0.0f;
    float d2 = v.x * v.x + v.y * v.y + zero * zero;
    if (now - lastMoveTick >= 1000 || !(d2 < 0.01f)) {
        CCModule* m = g_clientExoApp->GetModule();
        if (m->CurrentArea() != 0) {
            m = g_clientExoApp->GetModule();
            m->CurrentArea();
        }
        CCMovement* mv = creature->Movement();
        Math::Vector4f* mp = &mv->vec;
        v.x = mp->x;
        v.y = mp->y;
        mp = (Math::Vector4f*)((char*)mp + 0);
        v.z = mp->z;
        _mm_store_ps((float*)&v, _mm_sub_ps(*(__m128*)position, *(__m128*)&v));
        float len = v.x * v.x + v.y * v.y + v.z * v.z;
        len = (float)sqrt((double)len);
        if (0.10000000149011612 <= len) {
            if (creature->GetParty() != 0) {
                creature->GetParty()->MoveGroupTo((float*)position, true);
            }
        }
        lastMoveTick = now;
        *(__m128*)&lastMovePoint = *(__m128*)position;
    }
    return true;
}
