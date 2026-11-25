#include "SmartData/Attribute.h"
#include "ItemPossessor.h"  // verified class header (tools/adopt.py)
extern unsigned int g_inventoryFlags;





class CCParty {
public:
    int IsInParty(unsigned int id);
};

class CCCreature {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;   // 0x004
    CCParty* GetParty();
    void OnItemAdded(void* item);
};

struct InventoryFlagGuard {
    unsigned int saved;
    InventoryFlagGuard() {
        g_inventoryFlags = (saved = g_inventoryFlags) | 2;
    }
    ~InventoryFlagGuard() {
        g_inventoryFlags = saved;
    }
};

// FUNCTION: 0x006A2EE0
void CCCreature::OnItemAdded(void* item)
{
    if (((CCCreature*)((char*)this - 0x440))->GetParty() != 0)
    {
        unsigned int id = ((CCCreature*)((char*)this - 0x440))->attr.Get();
        if (((CCCreature*)((char*)this - 0x440))->GetParty()->IsInParty(id))
        {
            ((ItemPossessor*)this)->ItemPossessor::OnItemAdded(item);
            return;
        }
    }
    InventoryFlagGuard guard;
    ((ItemPossessor*)this)->ItemPossessor::OnItemAdded(item);
}
