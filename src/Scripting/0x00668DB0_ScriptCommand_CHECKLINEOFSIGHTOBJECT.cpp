#include <windows.h>
#include <xmmintrin.h>

struct Vec4 {
    float x, y, z, w;
};

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CCArea {
public:
    int pad0;
    SmartData::Attribute attr;
    bool LineOfSight(Vec4* a, Vec4* b, void* c, int d, int e);
};

class CCObject {
public:
    virtual void vslot00();
    int pad0[0x43];
    __m128 pos;
    int pad1[(0x254 - 0x130) / 4];
    int unk254;
    CCArea* Area();
};

class CGameObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual CCObject* GetObject();
};

class CClientExoApp {
public:
    CGameObject* GetGameObjectById(int id);
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern float g_lineOfSightEyeHeight;

class ScriptCommand {
public:
    int CHECKLINEOFSIGHTOBJECT(int commandId, int argumentCount);
};

// FUNCTION: 0x00668DB0
int ScriptCommand::CHECKLINEOFSIGHTOBJECT(int commandId, int argumentCount)
{
    int idA;
    int idB;
    Vec4 vB;
    Vec4 vA; vA.x = 0; vA.y = 0; vA.z = 0; vB.x = 0; vB.y = 0; vB.z = 0;
    int los = 0;
    if (g_pVirtualMachine->StackPopObject(&idA) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopObject(&idB) == 0)
        return -0x27f;
    CGameObject *a, *b; a = g_clientExoApp->GetGameObjectById(idA); b = g_clientExoApp->GetGameObjectById(idB);
    if (a != 0 && a->GetObject() != 0 && b != 0 && b->GetObject() != 0) {
        CCArea* area = a->GetObject()->Area();
        *(__m128*)&vA = a->GetObject()->pos;
        if (area != 0 && area->attr.Get() != b->GetObject()->unk254) return g_pVirtualMachine->StackPushInteger(0) != 0 ? 0 : -0x27e;
        {
            *(__m128*)&vB = b->GetObject()->pos;
            if (area != 0) {
                vA.z = vA.z + g_lineOfSightEyeHeight;
                vB.z = vB.z + g_lineOfSightEyeHeight;
                los = area->LineOfSight(&vA, &vB, 0, -1, 0x24) ? 1 : 0;
            }
        }
    }
    return g_pVirtualMachine->StackPushInteger(los) != 0 ? 0 : -0x27e;
}





