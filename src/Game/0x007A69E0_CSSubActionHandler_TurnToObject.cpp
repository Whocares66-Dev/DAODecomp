#include <xmmintrin.h>
// Supply the nonvirtual accessor omitted from the verified header, without
// replacing either verified class or changing its layout.
#define GetFlag GetObject(unsigned int index); int GetFlag
#include "SubAction.h"
#undef GetFlag

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

struct Vec3 {
    float x, y, z;
};

class CCCreature {
public:
    char pad0[0x120];
    Vec4 pos;
    int HasRangedWeapon();
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

class Vector3 {
public:
    static void Normalized(Vec3 *out, const Vec3 *v);
};

class CSSubActionHandler {
public:
    int TurnToward(CCCreature *creature, CDataArrays *arr, Vec3 *dir, unsigned int id, bool flag);
    int TurnToObject(void *subAction, void *owner);
};

// FUNCTION: 0x007A69E0
int CSSubActionHandler::TurnToObject(void *subAction, void *owner)
{
    CCCreature *creature = (CCCreature *)((void *(__thiscall *)(void *))(*(void ***)owner)[4])(owner);
    if (creature != 0 && ((int (__thiscall *)(void *))(*(void ***)creature)[116])(creature) != 1) {
        CDataArrays *arr = ((SubAction *)subAction)->data;
        if (arr != 0) {
            unsigned int id = arr->GetObject(0);
            CCCreature *target = (CCCreature *)g_clientExoApp->GetObjectById(id);
            if (target != 0) {
                __m128 s;
                Vec4 tmp;
                tmp.x = target->pos.x;
                tmp.y = target->pos.y;
                tmp.z = target->pos.z;
                Vec4 dir;
                bool flag = false;
                if (!creature->HasRangedWeapon()) {
                    Vec4 *r = (Vec4 *)((void *(__thiscall *)(void *, Vec4 *, Vec4 *))(*(void ***)target)[29])(target, &tmp, &creature->pos);
                    s = _mm_load_ps(&r->x);
                    flag = true;
                } else {
                    s = _mm_load_ps(&tmp.x);
                }
                _mm_store_ps(&tmp.x, _mm_sub_ps(s, _mm_load_ps(&creature->pos.x)));
                Vector3::Normalized((Vec3 *)&dir, (Vec3 *)&tmp);
                return TurnToward(creature, arr, (Vec3 *)&dir, id, flag);
            }
        }
    }
    return -1;
}
