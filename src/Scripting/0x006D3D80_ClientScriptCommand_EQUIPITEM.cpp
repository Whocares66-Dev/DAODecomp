#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCItem;

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    void Equip(CCItem* item, int slot, int unk);
};



// FUNCTION: 0x006D3D80
int ClientScriptCommand::EQUIPITEM(int id, int nArgs)
{
    int creatureId;
    int itemId;
    int slot;
    if (g_VirtualMachine->StackPopObject(&creatureId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopObject(&itemId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&slot) == 0)
        return -0x27f;
    CCCreature* creature = (CCCreature*)g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0) {
        CCItem* item = (CCItem*)g_clientExoApp->GetItemById(itemId);
        if (item != 0)
            creature->Equip(item, slot, -1);
    }
    return 0;
}
