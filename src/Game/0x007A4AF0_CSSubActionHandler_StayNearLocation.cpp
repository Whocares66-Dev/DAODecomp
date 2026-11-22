#include <xmmintrin.h>

struct __declspec(align(16)) Vec4f {
    float x;
    float y;
    float z;
    float w;
    Vec4f() : x(0), y(0), z(0) {}
};

// Supplement CDataArrays with the missing nonvirtual accessor until it is
// declared in the shared header. Keep GetFlag and the class layout unchanged.
#define GetFlag(params) GetFlag(params); Vec4f *GetVector(unsigned int index)
#include "SubAction.h"
#undef GetFlag

class CCObject {
public:
    int AddMoveToLocationSubAction(void *object, void *position, unsigned char flag, float value, int a, int b);
    int AddWaitSubAction(void *owner, int delayMs, int front);
};

class SubActions {
public:
    static bool __cdecl WithinBand(const Vec4f *a, const Vec4f *b, float p3, float p4);
};

class CSSubActionHandler {
public:
    int pad0[0x13];
    int StayNearLocation(void *subAction, void *owner);
};

// FUNCTION: 0x007A4AF0
int CSSubActionHandler::StayNearLocation(void *subAction, void *owner)
{
    SubAction *sa = (SubAction *)subAction;
    Vec4f v;
    void *creature = ((void *(__thiscall *)(void *))(*(void ***)owner)[4])(owner);
    if (creature != 0) {
        int r = ((int (__thiscall *)(void *))(*(void ***)creature)[0x1d0 / 4])(creature);
        if (r != 1) {
            *(__m128 *)&v = *(__m128 *)sa->data->GetVector(0);
            if (!SubActions::WithinBand((const Vec4f *)((char *)creature + 0x120), &v, 0.0f, 0.0f)) {
                CCObject *obj = (CCObject *)this;
                obj->AddMoveToLocationSubAction(owner, &v, 0, 0.0f, 0, 1);
                obj->AddWaitSubAction(owner, 300, 1);
                return 0;
            }
            return 1;
        }
    }
    return -3;
}
