#include <windows.h>
#include <xmmintrin.h>
#include "CProjectileManager.h"
#include "CProjectile.h"
#include "CClientExoApp.h"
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
        CProjectileManager* mgr = g_clientExoApp->projectileManager;
        CProjectile* p = mgr->NewProjectile();
        r = p->CGameObject_data.Get();
        p->projectileRow = a;
        *(__m128*)&p->sourcePosition = *(__m128*)&v1;
        *(__m128*)&p->destination = *(__m128*)&v2;
        p->targetId = b;
        p->attachedVfxRow = c;
        p->wideAngle = d != 0;
        p->eventTargetId = e;
        CItem* item = g_clientExoApp->GetItemById(b);
        // the item's slot 40 (0x00A61B10 in CItem's table 0x00B59728); CItem.h declares only its first two slots
        if (item == 0 || ((int (__thiscall *)(CItem*))(*(void***)item)[40])(item) == 0)
            g_clientExoApp->GetControlledCreatureArea();
        mgr->AddProjectile(p, 0);
        p->state = 2;
    }
    return g_VirtualMachine->StackPushObject(r) != 0 ? 0 : -0x27e;
}
