#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(void* out);
};

class CCPlaceable {
public:
    void ForScript_SetPlaceableState(int state, int flag);
};

class CClientExoApp {
public:
    CCPlaceable* GetPlaceableById(unsigned int id);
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
    int SETPLACEABLESTATE(int commandId, int argumentCount);
};

// FUNCTION: 0x006D78C0
int ClientScriptCommand::SETPLACEABLESTATE(int commandId, int argumentCount)
{
    int obj;
    int state;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&state) == 0)
        return -0x27f;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById((unsigned int)obj);
    if (p != 0)
        p->ForScript_SetPlaceableState(state, 0);
    return 0;
}
