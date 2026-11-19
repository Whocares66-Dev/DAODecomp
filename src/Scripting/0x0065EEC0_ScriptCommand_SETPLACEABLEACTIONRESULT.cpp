#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

// keeps its own CCPlaceable: DIFFERS 0x0065eec0 ScriptCommand::SETPLACEABLEACTIONRESULT  (151 bytes, original 150)
class CCPlaceable {
public:
    void ForScript_SetPlaceableActionResult(unsigned int param_1, bool param_2, bool param_3);
};

class CClientExoApp {
public:
    CCPlaceable* GetPlaceableById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETPLACEABLEACTIONRESULT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065EEC0
int ScriptCommand::SETPLACEABLEACTIONRESULT(int, int)
{
    unsigned int obj;
    int args[3];
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[2]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return -639;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById(obj);
    if (p != 0)
        p->ForScript_SetPlaceableActionResult(args[2], args[1] != 0, args[0] != 0);
    return 0;
}
