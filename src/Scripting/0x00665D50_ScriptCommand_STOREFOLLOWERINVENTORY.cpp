#include <windows.h>

class CCParty;
class ScriptBackend {
public:
    void ForScript_StoreFollowerInventory(int creature, int placeable);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetCreatureById(unsigned int id);
    int GetPlaceableById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int STOREFOLLOWERINVENTORY(int, int);
};

// FUNCTION: 0x00665D50
int ScriptCommand::STOREFOLLOWERINVENTORY(int, int)
{
    unsigned int a = 0;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    unsigned int b = 0;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    int creature = g_clientExoApp->GetCreatureById(a);
    int placeable = g_clientExoApp->GetPlaceableById(b);
    if (party != 0 && creature != 0 && placeable != 0) {
        ScriptBackend* backend = reinterpret_cast<ScriptBackend*>(party);
        backend->ForScript_StoreFollowerInventory(creature, placeable);
    }
    return 0;
}
