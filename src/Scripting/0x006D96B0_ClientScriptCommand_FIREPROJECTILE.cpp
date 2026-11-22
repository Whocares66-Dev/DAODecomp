#include <windows.h>
#include <xmmintrin.h>
// Supplement nonvirtual declarations missing from the partial verified header.
#define LoadModel() LoadModel(); void* New()
#define GetGameMode() GetGameMode(); CItem* GetItemById(unsigned int); void* GetControlledCreatureArea()
class CItem;
#include "CProjectileManager.h"  // verified class header (tools/adopt.py)
#undef GetGameMode
#undef LoadModel
#include "CItem.h"  // verified class header (tools/adopt.py)

__declspec(align(16)) struct Vec4 {
    float x, y, z;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* out);
    int StackPopVector(float* v);
    int StackPopObject(void* out);
    int StackPushObject(int value);
};
extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int FIREPROJECTILE(int commandId, int argumentCount);
};

// FUNCTION: 0x006D96B0
int ClientScriptCommand::FIREPROJECTILE(int commandId, int argumentCount)
{
    int a = 0;
    if (g_VirtualMachine->StackPopInteger(&a) == 0)
        return -0x27f;
    Vec4 v1;
    v1.x = 0.0f;
    v1.y = 0.0f;
    v1.z = 0.0f;
    if (g_VirtualMachine->StackPopVector(&v1.x) == 0)
        return -0x27f;
    Vec4 v2;
    v2.x = 0.0f;
    v2.y = 0.0f;
    v2.z = 0.0f;
    if (commandId == 0x9c && g_VirtualMachine->StackPopVector(&v2.x) == 0)
        return -0x27f;
    int b = -1;
    if (commandId == 0x9d && g_VirtualMachine->StackPopObject(&b) == 0)
        return -0x27f;
    int c = 0;
    if (g_VirtualMachine->StackPopInteger(&c) == 0)
        return -0x27f;
    int d = 0;
    if (commandId == 0x9c && g_VirtualMachine->StackPopInteger(&d) == 0)
        return -0x27f;
    int e = -1;
    if (g_VirtualMachine->StackPopObject(&e) == 0)
        return -0x27f;
    int r = -1;
    if (a != 0) {
        CProjectileManager* mgr = *(CProjectileManager**)((char*)g_clientExoApp + 0x104);
        CProjectile* p = (CProjectile*)((CProjectile*)mgr)->New();
        r = p->objectId.Get();
        p->projectileRow = a;
        *(__m128*)((char*)p + 0x4D0) = *(__m128*)&v1;
        *(__m128*)((char*)p + 0x4E0) = *(__m128*)&v2;
        p->field4c0 = b;
        *(int*)&p->pad4ac[0] = c;
        *(bool*)&p->pad4b9[0] = d != 0;
        *(int*)((char*)p + 0x4C4) = e;
        CItem* item = (CItem*)g_clientExoApp->GetItemById(b);
        if (item == 0 || ((int (__thiscall *)(CItem*))(*(void***)item)[40])(item) == 0)
            g_clientExoApp->GetControlledCreatureArea();
        mgr->AddProjectile(p, 0);
        *(int*)&p->pad448[0] = 2;
    }
    return g_VirtualMachine->StackPushObject(r) != 0 ? 0 : -0x27e;
}
