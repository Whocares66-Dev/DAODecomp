#include "SmartData/Attribute.h"
#include "ItemPossessor.h"  // verified class header (tools/adopt.py)


class CCParty;



class CClientExoApp {
public:
    int GetControlledCreatureId();
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    int pad0[0x70 / 4];
    void RemoveItemAbilityFromMembers(void* item);
    void OnItemRemoved(void* item);
};

// FUNCTION: 0x00631470
void CCParty::OnItemRemoved(void* item)
{
    ((ItemPossessor*)this)->ItemPossessor::OnItemRemoved(item);
    unsigned int id;
    if (g_clientExoApp == 0) {
        id = 0xffffffff;
    } else {
        id = g_clientExoApp->GetControlledCreatureId();
    }
    int creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        ((ItemPossessor*)(creature + 0x440))->RaiseInventoryRemovedEvent(item);
    }
    unsigned int ability = ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)item + 0x660))->Get();
    if (ability != 200000) {
        ((CCParty*)((char*)this - 0x70))->RemoveItemAbilityFromMembers(item);
    }
}
