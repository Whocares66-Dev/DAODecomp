#include <windows.h>

class CCPlaceable {
public:
    void ForScript_SetTrapDetected(int value, bool flag);
};

class CClientExoApp {
public:
    CCPlaceable* GetPlaceableById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopObject(unsigned int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETTRAPDETECTED(int, int);
};

// FUNCTION: 0x0065A740
int ScriptCommand::SETTRAPDETECTED(int, int)
{
    int value = 0;
    unsigned int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        p->ForScript_SetTrapDetected(value, false);
    return 0;
}
