#include <windows.h>

class CCPlaceable {
public:
    void ForScript_SetPlaceableState(int state, int flag);
};

class CClientExoApp {
public:
    CCPlaceable* GetPlaceableById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETPLACEABLESTATE(int, int);
};

// FUNCTION: 0x0065EE60
int ScriptCommand::SETPLACEABLESTATE(int, int)
{
    unsigned int obj;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        p->ForScript_SetPlaceableState(value, 0);
    return 0;
}
