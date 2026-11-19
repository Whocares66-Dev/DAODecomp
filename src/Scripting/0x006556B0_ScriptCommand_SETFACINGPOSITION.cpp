#include <windows.h>
#include <xmmintrin.h>

struct __declspec(align(16)) Vector3 {
    float x, y, z, w;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

class CCObject {
public:
    virtual void* ReturnThis();
    virtual void* vf1();
    virtual void* vf2();
    virtual void* vf3();
    virtual void* vf4();
    virtual void* vf5();
    virtual void* vf6();
    int pad[(0x110 - 4) / 4];
    Vector3 position;
};

class ScriptBackend {
public:
    static void __cdecl SetFacing(CCObject* param_1, Vector3* param_2);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopVector(float* v);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SETFACINGPOSITION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006556B0
int ScriptCommand::SETFACINGPOSITION(int, int)
{
    int id;
    Vector3 tmp;
    Vector3 diff;
    Vector3 pos;
    CCObject* obj;
    Vector3* n;

    pos.x = 0.0;
    pos.y = 0.0;
    pos.z = 0.0;
    diff.x = 0.0;
    diff.y = 0.0;
    diff.z = 0.0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector(&pos.x) == 0)
        return -639;
    obj = (CCObject*)g_clientExoApp->GetGameObjectById(id);
    if (obj == 0)
        return 0;
    if (obj->vf6() == 0)
        return 0;
    obj = (CCObject*)obj->vf6();
    if (obj == 0)
        return 0;
    if (obj->vf6() == 0)
        return 0;
    *(__m128*)&diff = _mm_sub_ps(*(__m128*)&pos, *(__m128*)&obj->position);
    n = Vector3::Normalized(&tmp, &diff);
    *(__m128*)&diff = *(__m128*)n;
    ScriptBackend::SetFacing(obj, &diff);
    return 0;
}
