#include <windows.h>

class CCParty;

class ScriptBackend {
public:
    void ForScript_RestorePartyInventory(int placeable);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetPlaceableById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int RESTOREPARTYINVENTORY(int, int);
};

// FUNCTION: 0x00665DF0
int ScriptCommand::RESTOREPARTYINVENTORY(int, int)
{
    int obj = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    int placeable = g_clientExoApp->GetPlaceableById(obj);
    if (party != 0 && placeable != 0)
        ((ScriptBackend*)party)->ForScript_RestorePartyInventory(placeable);
    return 0;
}
