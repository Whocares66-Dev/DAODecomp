#include <windows.h>
#include <xmmintrin.h>
class Vector3;
// Supplement the incomplete CDataArrays interface for this TU only.
// Both functions are nonvirtual; this adds no storage or vtable entry.
#define GetFlag(indexDecl) GetFlag(indexDecl); Vector3 *GetVector(unsigned int index)
#include "SubAction.h"
#undef GetFlag

class Vector3 {
public:
    float x, y, z;
    static void Normalized(Vector3 *__restrict out, const Vector3 *v);
};

class CCCreature {
public:
    int pad0[0x48];
    __m128 pos;
};

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class CSSubActionHandler {
public:
    int pad0;
    int TurnToward(void *owner, CDataArrays *arrays, Vector3 *v, int a, int b);
    int TurnToPoint(void *subAction, void *owner);
};

// FUNCTION: 0x007A6AF0
int CSSubActionHandler::TurnToPoint(void *subAction, void *owner)
{
    CCCreature *c = (CCCreature *)((void *(__thiscall *)(void *))(*(void ***)owner)[4])(owner);
    if (c != 0) {
        if (((int (__thiscall *)(void *))(*(void ***)c)[0x74])(c) != 1) {
            CDataArrays *arrays = ((SubAction *)subAction)->data;
            if (arrays != 0) {
                Vector3 *v = arrays->GetVector(0);
                __m128 p = c->pos;
                Vec4 d;
                d.x = v->x;
                d.y = v->y;
                d.z = v->z;
                *(__m128 *)&d = _mm_sub_ps(*(__m128 *)&d, p);
                Vec4 out;
                Vector3::Normalized((Vector3 *)&out, (Vector3 *)&d);
                return TurnToward(c, arrays, (Vector3 *)&out, -1, 1);
            }
        }
    }
    return -1;
}
