#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    ~wstring();
};
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

typedef bool (__thiscall *GUIFindFn)(void* self, std::wstring* a, std::wstring* b);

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
    int GUIFINDELEMENT(int commandId, int argumentCount);
private:
    int unk04[4];
    int unk14;
};

// FUNCTION: 0x006D5F90
int ClientScriptCommand::GUIFINDELEMENT(int commandId, int argumentCount)
{
    std::wstring a;
    std::wstring b;
    if (g_VirtualMachine->StackPopString(&a) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&b) == 0)
        return -0x27f;
    bool found = false;
    void* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        int* vt = *(int**)gui;
        GUIFindFn fn = (GUIFindFn)vt[0x13c / 4];
        found = fn(gui, &a, &b);
    }
    if (g_VirtualMachine->StackPushInteger(found ? 1 : 0) == 0)
        return -0x27e;
    return 0;
}
