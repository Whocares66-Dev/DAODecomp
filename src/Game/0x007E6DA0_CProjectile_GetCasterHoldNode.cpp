#include "ECBase/ECString.h"

struct HoldItem {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(ECBase::ECString* name);
};

struct Holder {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual HoldItem* vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual int vf31(unsigned int hook);
};

struct HoldBinding {
    char pad0[4];
    Holder* holder;
};

struct HoldNode {
    char pad0[0x18];
    HoldBinding* binding;
};

struct HoldProvider {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual HoldNode* vf24();
};

struct CExoObject {
    char pad0[0x70];
    HoldProvider provider;
};

struct CClientExoApp {
    CExoObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

struct CProjectile {
    char pad0[0x4b4];
    int casterHook;
    bool fromAbility;
    bool wideAngle;
    bool usesAmmunition;
    unsigned int casterId;

    int GetCasterHoldNode();
};

// The node name is the caller's temporary, built before the hold item is reached (no /GS buffer cookie).
static __forceinline int HoldItemNamed(const ECBase::ECString& name, Holder* holder)
{
    return holder->vf19()->vf4((ECBase::ECString*)&name);
}

// FUNCTION: 0x007E6DA0
int CProjectile::GetCasterHoldNode()
{
    int result = 0;
    CExoObject* obj = g_clientExoApp->GetObjectById(casterId);
    if (obj) {
        HoldNode* node = obj->provider.vf24();
        if (node) {
            Holder* holder = node->binding->holder;
            if (holder) {
                if (casterHook != 0) {
                    result = holder->vf31(casterHook);
                } else if (holder->vf19()) {
                    result = HoldItemNamed(L"Prop01", holder);
                }
            }
        }
    }
    return result;
}
