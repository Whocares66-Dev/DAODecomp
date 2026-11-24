#include <windows.h>
#include <xmmintrin.h>
#include "CProjectileManager.h"
#include "CProjectile.h"
#include "CClientExoApp.h"

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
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
        CProjectileManager* mgr = g_clientExoApp->projectileManager;
        CProjectile* p = mgr->NewProjectile();
        ret = p->CGameObject_data.Get();
        p->projectileRow = nType;
        *(__m128*)&p->sourcePosition = *(__m128*)&src;
        *(__m128*)&p->destination = *(__m128*)&tgt;
        p->targetId = obj;
        p->attachedVfxRow = crust;
        p->wideAngle = wide != 0;
        p->eventTargetId = event;
        CItem* item = g_clientExoApp->GetItemById((unsigned int)obj);
        // the item's slot 40 (0x00A61B10 in CItem's table 0x00B59728); CItem.h declares only its first two slots
        if (item == 0 || ((ItemFn)(*(void***)item)[40])(item) == 0)
            g_clientExoApp->GetControlledCreatureArea();
        mgr->AddProjectile(p, 0);
        p->state = 2;
    }
    return g_pVirtualMachine->StackPushObject(ret) ? 0 : -638;
}
