#include <windows.h>
#include <xmmintrin.h>
#undef GetObject
class Vector3;
// Supplement accessors absent from the shared CDataArrays declaration.
#define DefineSaveStruct(...) DefineSaveStruct(__VA_ARGS__); int GetObject(unsigned int index); Vector3 *GetVector(unsigned int index)
#include "SubAction.h"
#undef DefineSaveStruct
#undef GetObject

class __declspec(align(16)) Vector3 {
public:
    float x, y, z, w;
    static Vector3* __cdecl Normalized(Vector3* out, const Vector3* v);
    static float __cdecl AngleBetweenUnitDegrees(void* a, void* b);
};

class CCCreature;
class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature* AsCreature();
    int pad0[0x110 / 4];
    Vector3 position;
    int ForScript_IsDead();
};

class CCCreature {
public:
    int pad0[0x120 / 4];
    Vector3 position;
    float facingX, facingY, facingZ;
    int pad1[(0xc60 - 0x13c) / 4];
    int *unkC60;
};
class Combat {
public:
    static bool __cdecl LineOfSight(CCCreature *obj, CCObject *target, unsigned int id, int flag);
    static bool __cdecl LineOfSightToPoint(CCCreature *obj, float *point, unsigned int ignoreId);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

class CSSubActionHandler {
public:
    int AimWait(void *subAction, CCObject *owner);
};

// FUNCTION: 0x007A2410
int CSSubActionHandler::AimWait(void *subAction, CCObject *owner)
{
    SubAction *sa = (SubAction *)subAction;
    CCCreature *obj = owner->AsCreature();
    if (obj == 0) {
        return -3;
    }
    if (sa->data->GetFlag(0) == 0) {
        sa->durationMs = obj->unkC60[0x60 / 4];
        sa->data->SetFlag(0, 1);
    }
    typedef int (__thiscall *RemainingMsWithContext)(void *, SubAction *);
    if (reinterpret_cast<RemainingMsWithContext>(&SubAction::RemainingMs)(this, sa) <= 0) {
        return 1;
    }
    Vector3 pt, delta, out, result;
    Vector3 facing;
    unsigned int id = sa->data->GetObject(0);
    CCObject *target = (CCObject *)g_clientExoApp->GetObjectById(id);
    result.x = 0.0f; result.y = 0.0f; result.z = 0.0f;
    if (target != 0) {
        if (target->ForScript_IsDead() != 0) return -7;
        if (!Combat::LineOfSight(obj, target, id, 0)) return -1;
        _mm_store_ps((float *)&pt, _mm_sub_ps(_mm_load_ps((float *)&target->position), _mm_load_ps((float *)&obj->position)));
        _mm_store_ps((float *)&result, _mm_load_ps((float *)Vector3::Normalized(&delta, &pt)));
    } else {
        CDataArrays *arrays = sa->data;
        Vector3 *p = arrays->GetVector(0);
        pt.x = p->x; pt.y = p->y; pt.z = p->z;
        if (!Combat::LineOfSightToPoint(obj, &pt.x, 0xffffffff)) return -1;
        _mm_store_ps((float *)&delta, _mm_sub_ps(_mm_load_ps((float *)&pt), _mm_load_ps((float *)&obj->position)));
        _mm_store_ps((float *)&result, _mm_load_ps((float *)Vector3::Normalized(&out, &delta)));
    }

    facing.x = obj->facingX; facing.y = obj->facingY; facing.z = obj->facingZ;
    float ang = Vector3::AngleBetweenUnitDegrees(&facing, &result);
    if (ang > 67.5f) {
        return -1;
    }
    return 0;
}
