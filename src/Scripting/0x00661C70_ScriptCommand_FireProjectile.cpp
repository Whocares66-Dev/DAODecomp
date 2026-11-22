#include <windows.h>
#include <xmmintrin.h>
// Supplement nonvirtual declarations absent from the partial verified header.
#define LoadModel() LoadModel(); void* New()
#define GetGameMode() GetGameMode(); void* GetItemById(unsigned int); void GetControlledCreatureArea()
#include "CProjectileManager.h"
#undef GetGameMode
#undef LoadModel

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

// The partial application header exposes no data members yet.
struct ProjectileClientApp : CClientExoApp {
    int pad0[0x41];
    CProjectileManager* projectileManager;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopObject(int* value);
    int StackPopVector(float* v);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int FireProjectile(int, int);
};

typedef int (__thiscall *ItemFn)(void*);

// FUNCTION: 0x00661C70
int ScriptCommand::FireProjectile(int cmd, int argc)
{
    int nType = 0;
    if (g_pVirtualMachine->StackPopInteger(&nType) == 0)
        return -639;
    Vec4 src;
    src.x = 0.0f;
    src.y = 0.0f;
    src.z = 0.0f;
    if (g_pVirtualMachine->StackPopVector(&src.x) == 0)
        return -639;
    Vec4 tgt;
    tgt.x = 0.0f;
    tgt.y = 0.0f;
    tgt.z = 0.0f;
    if (cmd == 0xc1) {
        if (g_pVirtualMachine->StackPopVector(&tgt.x) == 0)
            return -639;
    }
    int obj = -1;
    if (cmd == 0x172) {
        if (g_pVirtualMachine->StackPopObject(&obj) == 0)
            return -639;
    }
    int crust = 0;
    if (g_pVirtualMachine->StackPopInteger(&crust) == 0)
        return -639;
    int wide = 0;
    if (cmd == 0xc1) {
        if (g_pVirtualMachine->StackPopInteger(&wide) == 0)
            return -639;
    }
    int event = -1;
    if (g_pVirtualMachine->StackPopObject(&event) == 0)
        return -639;

    int ret = -1;
    if (nType != 0) {
        CProjectileManager* mgr = ((ProjectileClientApp*)g_clientExoApp)->projectileManager;
        CProjectile* p = (CProjectile*)((CProjectile*)mgr)->New();
        ret = p->objectId.Get();
        p->projectileRow = nType;
        *(__m128*)((char*)p + 0x4D0) = *(__m128*)&src;
        *(__m128*)((char*)p + 0x4E0) = *(__m128*)&tgt;
        p->field4c0 = obj;
        *(int*)&p->pad4ac[0] = crust;
        *(bool*)&p->pad4b9[0] = wide != 0;
        *(int*)((char*)p + 0x4C4) = event;
        void* item = g_clientExoApp->GetItemById((unsigned int)obj);
        if (item == 0 || ((ItemFn)(*(void***)item)[40])(item) == 0)
            g_clientExoApp->GetControlledCreatureArea();
        mgr->AddProjectile(p, 0);
        *(int*)&p->pad448[0] = 2;
    }
    return g_pVirtualMachine->StackPushObject(ret) ? 0 : -638;
}
