#include <windows.h>
#include <math.h>
#include <xmmintrin.h>

namespace std {
class wstring {
public:
    wchar_t pad[10];
    int size;
    int pad2;
    wstring();
    ~wstring();
};
}

namespace Math { struct __declspec(align(16)) Vector4f { float x, y, z, w; }; }

#pragma pack(push, 1)
class CResRef {
public:
    int pad[16]; char unk40;
    CResRef(std::wstring* s);
};

#pragma pack(pop)
class Stub {
public:
    float pos[3];
    float unk0C;
    float ori[3];
    void NoOp();
};

void operator_delete(void* p);

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CCCreature {
public:
    char pad0[0xb60];
    int unkB60;
    int padB64[29];
    int unkBD8;
    void ResetPooledCreature();
};

class CCObject {
public:
    virtual ~CCObject();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature* ReturnZero_10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30();
    virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40();
    virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50();
    virtual void vf54(); virtual void vf58(); virtual void vf5C(); virtual void vf60();
    virtual void vf64(); virtual void vf68(); virtual void vf6C(); virtual void vf70();
    virtual void vf74(); virtual void vf78(); virtual void vf7C(); virtual void vf80();
    virtual void vf84(); virtual void vf88(); virtual void vf8C(); virtual void vf90();
    virtual void vf94(); virtual void vf98(); virtual void vf9C(); virtual void vfA0();
    virtual void vfA4(); virtual void vfA8(); virtual void vfAC(); virtual void vfB0();
    virtual void vfB4(); virtual void vfB8(); virtual void vfBC(); virtual void vfC0();
    virtual void vfC4(); virtual void vfC8(); virtual void vfCC(); virtual void vfD0();
    virtual void vfD4(); virtual void vfD8(); virtual void vfDC(); virtual void vfE0();
    virtual void vfE4(); virtual void vfE8(); virtual void vfEC(); virtual void vfF0();
    virtual void vfF4(); virtual void vfF8(); virtual void vfFC(); virtual void vf100();
    virtual void vf104(); virtual void vf108(); virtual void vf10C(); virtual void vf110();
    virtual void vf114(); virtual void vf118(); virtual void vf11C(); virtual void vf120();
    virtual void vf124(); virtual void vf128(); virtual void vf12C(); virtual void vf130();
    virtual void vf134(); virtual void vf138(); virtual void vf13C(); virtual void SetActive(bool);
    void SetOrientation(const Math::Vector4f* v);
    void SetEventScript(std::wstring* name);
    SmartData::Attribute attr;
};

class CCArea {
public:
    CCObject* CreateObject(int type, CResRef* templateRef, const Math::Vector4f* position);
};

class CClientExoApp {
public:
    CCArea* GetControlledCreatureArea();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopResource(std::wstring* out);
    int StackPopEngineStructure(int a, Stub** out);
    int StackPopString(std::wstring* out);
    int StackPushObject(void* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CREATEOBJECT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00669550
int ScriptCommand::CREATEOBJECT(int, int argc)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    std::wstring resource;
    if (g_pVirtualMachine->StackPopResource(&resource) == 0)
        return -639;
    Stub* p = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, &p) == 0)
        return -639;
    std::wstring name;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    int active = 1;
    if (g_pVirtualMachine->StackPopInteger(&active) == 0)
        return -639;
    int c4 = 0;
    if (argc > 5) {
        if (g_pVirtualMachine->StackPopInteger(&c4) == 0)
            return -639;
    }
    void* result = (void*)-1;
    CCArea* area = g_clientExoApp->GetControlledCreatureArea();
    if (area) {
        a = (int)(log((double)a) / log(2.0)) + 1;
        __declspec(align(1)) CResRef ref(&resource);
        Math::Vector4f pos;
        pos.x = p->pos[0];
        pos.y = p->pos[1];
        pos.z = p->pos[2];
        CCObject* obj = area->CreateObject(a, &ref, &pos);
        if (obj) {
            Math::Vector4f ori;
            ori.x = p->ori[0];
            ori.y = p->ori[1];
            ori.z = p->ori[2];
            obj->SetOrientation(&ori);
            obj->SetActive(active != 0);
            if (name.size != 0)
                obj->SetEventScript(&name);
            CCCreature* c = (CCCreature*)obj->ReturnZero_10();
            if (c && c->unkB60 != 0) {
                c->ResetPooledCreature();
                if (c4 != 0)
                    c->unkBD8 = c4;
            }
            result = obj->attr.Get();
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return -638;
    {
        if (p) {
            Stub* dead = p;
            dead->NoOp();
            operator_delete(dead);
            p = 0;
        }
        return 0;
    }
}
