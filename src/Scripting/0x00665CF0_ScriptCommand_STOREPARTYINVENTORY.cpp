#include <windows.h>

class CCParty;

class CVirtualMachine {
public:
    int StackPopObject(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetPlaceableById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptBackend {
public:
    void ForScript_StorePartyInventory(int placeable);
};

class ScriptCommand {
public:
    int STOREPARTYINVENTORY(int, int);
};

// FUNCTION: 0x00665CF0
int ScriptCommand::STOREPARTYINVENTORY(int, int)
{
    int obj = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    int placeable = g_clientExoApp->GetPlaceableById(obj);
    if (party != 0 && placeable != 0)
        ((ScriptBackend*)party)->ForScript_StorePartyInventory(placeable);
    return 0;
}
