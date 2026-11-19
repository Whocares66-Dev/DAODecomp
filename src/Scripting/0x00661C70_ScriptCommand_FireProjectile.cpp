#include <windows.h>
#include <xmmintrin.h>

namespace SmartData {
class Attribute {
public:
    int Get();
    int unk0;
};
}

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

class CProjectile {
public:
    void* New();
    int pad0;
    SmartData::Attribute attr4;
    int pad1[(0x448 - 8) / 4];
    int state448;
    int pad2[(0x4A4 - 0x44C) / 4];
    int type4A4;
    int crust4AC_pad[1];
    int crust4AC;
    int pad3[2];
    unsigned char pad3b;
    bool wide4B9;
    short pad4[3];
    int obj4C0;
    int event4C4;
    int pad5[2];
    Vec4 src4D0;
    Vec4 tgt4E0;
};

class CProjectileManager {
public:
    void AddProjectile(CProjectile* projectile, int flag);
};

class CClientExoApp {
public:
    int pad0[0x41];
    CProjectileManager* projectileManager;
    void* GetItemById(unsigned int id);
    void GetControlledCreatureArea();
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
        CProjectile* p = (CProjectile*)((CProjectile*)mgr)->New();
        ret = p->attr4.Get();
        p->type4A4 = nType;
        *(__m128*)&p->src4D0 = *(__m128*)&src;
        *(__m128*)&p->tgt4E0 = *(__m128*)&tgt;
        p->obj4C0 = obj;
        p->crust4AC = crust;
        p->wide4B9 = wide != 0;
        p->event4C4 = event;
        void* item = g_clientExoApp->GetItemById((unsigned int)obj);
        if (item == 0 || ((ItemFn)(*(void***)item)[40])(item) == 0)
            g_clientExoApp->GetControlledCreatureArea();
        mgr->AddProjectile(p, 0);
        p->state448 = 2;
    }
    return g_pVirtualMachine->StackPushObject(ret) ? 0 : -638;
}
