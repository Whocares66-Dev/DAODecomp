#include <windows.h>

class CCObject {
public:
    void PlayOverlayAnimation(int animId, int force, float blend);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(void* out);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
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
    virtual void unk3C(int value);
    int PLAYFIREANDFORGETANIMATION(int id, int nArgs);
};

// FUNCTION: 0x006D4120
int ClientScriptCommand::PLAYFIREANDFORGETANIMATION(int id, int nArgs)
{
    int obj = -1;
    int anim;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&anim) == 0)
        return -0x27f;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->PlayOverlayAnimation((unsigned short)anim, 0, 5.0f);
    return 0;
}
