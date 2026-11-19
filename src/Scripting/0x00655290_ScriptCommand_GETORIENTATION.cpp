#include <windows.h>
#include <xmmintrin.h>

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class CVirtualMachine {
public:
    int StackPopObject(int* id);
    int StackPushVector(Vec4* v);
};

class CGameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18();
    int pad0[(0x120 - 4) / 4];
    Vec4 vec;
};

class CClientExoApp {
public:
    CGameObject* GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETORIENTATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00655290
int ScriptCommand::GETORIENTATION(int, int)
{
    int id;
    Vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CGameObject* o = g_clientExoApp->GetGameObjectById(id);
    if (o != 0) {
        if (o->vf18() != 0) {
            o = (CGameObject*)o->vf18();
            if (o != 0) {
                if (o->vf18() != 0) {
                    *(__m128*)&v = *(__m128*)&o->vec;
                }
            }
        }
    }
    return g_pVirtualMachine->StackPushVector(&v) != 0 ? 0 : -638;
}
