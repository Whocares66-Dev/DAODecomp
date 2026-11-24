#include "SmartData/Attribute.h"
#include <windows.h>
#include <xmmintrin.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class CVirtualMachine {
public:
    int StackPopObject(int* id);
    int StackPushVector(Vec4* v);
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
                    *(__m128*)&v = *(__m128*)((char*)o + 0x130);
                }
            }
        }
    }
    return g_pVirtualMachine->StackPushVector(&v) != 0 ? 0 : -638;
}
