#include <windows.h>

class CCParty {
public:
    bool IsSelected(unsigned int id);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* obj);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISCONTROLLED(int, int);
};

// FUNCTION: 0x00660C90
int ScriptCommand::ISCONTROLLED(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    unsigned int sel = g_clientExoApp->GetParty()->IsSelected(id);
    int r = g_pVirtualMachine->StackPushInteger(sel);
    if (r != 0)
        return 0;
    return -638;
}
