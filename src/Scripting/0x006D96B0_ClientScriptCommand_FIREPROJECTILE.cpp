#include <windows.h>
#include <xmmintrin.h>

namespace SmartData {
class Attribute {
public:
    int pad;
    int Get();
};
}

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

class CItem {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void vslot3C();
    virtual void vslot40();
    virtual void vslot44();
    virtual void vslot48();
    virtual void vslot4C();
    virtual void vslot50();
    virtual void vslot54();
    virtual void vslot58();
    virtual void vslot5C();
    virtual void vslot60();
    virtual void vslot64();
    virtual void vslot68();
    virtual void vslot6C();
    virtual void vslot70();
    virtual void vslot74();
    virtual void vslot78();
    virtual void vslot7C();
    virtual void vslot80();
    virtual void vslot84();
    virtual void vslot88();
    virtual void vslot8C();
    virtual void vslot90();
    virtual void vslot94();
    virtual void vslot98();
    virtual void vslot9C();
    virtual int vslotA0();
};

class CProjectileManager {
public:
    void AddProjectile(void* projectile, void* arg);
};

class CProjectile {
public:
    void* New();
    char pad0[4];
    SmartData::Attribute attr;
    char pad1[0x448 - 8];
    int unk448;
    char pad2[0x4a4 - 0x44c];
    int unk4A4;
    char pad3[0x4ac - 0x4a8];
    int unk4AC;
    char pad4[0x4b9 - 0x4b0];
    bool unk4B9;
    char pad5[0x4c0 - 0x4ba];
    int unk4C0;
    int unk4C4;
    char pad6[0x4d0 - 0x4c8];
    Vec4 unk4D0;
    Vec4 unk4E0;
};

class CClientExoApp {
public:
    char pad0[0x104];
    CProjectileManager* projectileManager;
    void* GetItemById(unsigned int id);
    void* GetControlledCreatureArea();
};
extern CClientExoApp* g_clientExoApp;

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
        CProjectile* p = (CProjectile*)((CProjectile*)mgr)->New();
        r = p->attr.Get();
        p->unk4A4 = a;
        *(__m128*)&p->unk4D0 = *(__m128*)&v1;
        *(__m128*)&p->unk4E0 = *(__m128*)&v2;
        p->unk4C0 = b;
        p->unk4AC = c;
        p->unk4B9 = d != 0;
        p->unk4C4 = e;
        CItem* item = (CItem*)g_clientExoApp->GetItemById(b);
        if (item == 0 || item->vslotA0() == 0)
            g_clientExoApp->GetControlledCreatureArea();
        mgr->AddProjectile(p, 0);
        p->unk448 = 2;
    }
    return g_VirtualMachine->StackPushObject(r) != 0 ? 0 : -0x27e;
}
