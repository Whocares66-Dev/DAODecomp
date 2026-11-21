#include <windows.h>
#include <xmmintrin.h>

struct Vector3 {
    float x, y, z, w;
    __forceinline Vector3() {}
    __forceinline Vector3(const Vector3& v) { *(__m128*)this = *(__m128*)&v; }
    __forceinline Vector3& operator=(const Vector3& v) { *(__m128*)this = *(__m128*)&v; return *this; }
    static float Magnitude(const Vector3& v);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual int vf6();
};

class ScriptCommand {
public:
    int GETDISTANCEBETWEENOBJECTS(int, int);
};

__forceinline Vector3 Subtract(Vector3 b, Vector3 a) { __declspec(align(16)) Vector3 d; *(__m128*)&d = _mm_sub_ps(*(__m128*)&b,*(__m128*)&a); return d; }
// FUNCTION: 0x00655A50
int ScriptCommand::GETDISTANCEBETWEENOBJECTS(int, int)
{
    float dist = -1.0f;
    int id1;
    if (g_pVirtualMachine->StackPopObject(&id1) == 0)
        return -0x27f;
    int id2;
    if (g_pVirtualMachine->StackPopObject(&id2) == 0)
        return -0x27f;
    CCObject* o1 = (CCObject*)g_clientExoApp->GetGameObjectById(id1);
    CCObject* o2 = (CCObject*)g_clientExoApp->GetGameObjectById(id2);
    if (o1 != 0 && o1->vf6() != 0 && o2 != 0 && o2->vf6() != 0) {
        o1 = (CCObject*)o1->vf6();
        o2 = (CCObject*)o2->vf6();
        if (o1 != 0 && o2 != 0 && o1->vf6() != 0 && o2->vf6() != 0) {
            __declspec(align(16)) Vector3 diff;
*(__m128*)&diff = *(__m128*)&Subtract(*(Vector3*)((char*)o2+0x120), *(Vector3*)((char*)o1+0x120));
            dist = Vector3::Magnitude(diff);
        }
    }
    return g_pVirtualMachine->StackPushFloat(dist) ? 0 : -0x27e;
}

