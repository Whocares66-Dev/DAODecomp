#include "SmartData/Attribute.h"
#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
// Supplement the partial header with the inventory transfer operation.
#define MoveItemFindingPlace(itemArg, destArg) MoveItemFindingPlace(itemArg, destArg); \
    static ItemMove MoveAllItems(void* dest, void* src)
#include "ItemMove.h"  // verified class header (tools/adopt.py)
#undef MoveItemFindingPlace





class CCParty;

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetControlledCreatureId();
    int GetCreatureById(unsigned int id);
    int GetPlaceableById(unsigned int id);
    char pad0[0x114];
    int gameModeController;
};

class CCreature {
public:
    char pad0[0xbf0];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

class CPlaceable {
public:
    char pad0[0x678];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D5E20
int ClientScriptCommand::PERFORMLOOTOBJECT(int commandId, int argumentCount)
{
    int obj;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_clientExoApp->gameModeController != 0) {
        g_clientExoApp->GetParty();
        unsigned int id;
        if (g_clientExoApp == 0)
            id = 0xffffffff;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        int a = g_clientExoApp->GetCreatureById(id);
        int b = g_clientExoApp->GetPlaceableById(obj);
        if (a != 0 && b != 0) {
            CCreature* cr = (CCreature*)a;
            CPlaceable* pl = (CPlaceable*)b;
            ItemLocation::MoveAllItems(pl->attr.Get(), cr->attr.Get());
        }
    }
    return 0;
}
