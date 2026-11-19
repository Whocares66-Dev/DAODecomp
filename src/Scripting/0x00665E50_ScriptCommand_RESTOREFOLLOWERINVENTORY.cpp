#include <windows.h>

class CCParty {
public:
    int unk0;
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

class ScriptBackend {
public:
    void ForScript_RestoreFollowerInventory(int creature, int placeable);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int RESTOREFOLLOWERINVENTORY(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00665E50
int ScriptCommand::RESTOREFOLLOWERINVENTORY(int, int)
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
        reinterpret_cast<ScriptBackend*>(party)->ForScript_RestoreFollowerInventory(creature, placeable);
    }
    return 0;
}
