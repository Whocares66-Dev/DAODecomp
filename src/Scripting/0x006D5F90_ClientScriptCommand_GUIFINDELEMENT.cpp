#include "ClientScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

typedef bool (__thiscall *GUIFindFn)(void* self, ECBase::ECString* a, ECBase::ECString* b);



// FUNCTION: 0x006D5F90
int ClientScriptCommand::GUIFINDELEMENT(int commandId, int argumentCount)
{
    ECBase::ECString a;
    ECBase::ECString b;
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
