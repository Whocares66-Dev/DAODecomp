#include "SmartData/Attribute.h"
#include "ItemPossessor.h"  // verified class header (tools/adopt.py)


class CCParty;



extern unsigned int g_inventoryFlags;

class InventoryFlagScope {
public:
    unsigned int saved;
    InventoryFlagScope(unsigned int bits)
    {
        saved = g_inventoryFlags;
        g_inventoryFlags = g_inventoryFlags | bits;
    }
    ~InventoryFlagScope()
    {
        g_inventoryFlags = saved;
    }
};

class CCParty {
public:
    int IsInParty(unsigned int id);
};

class CCCreature {
public:
    int pad0[0x440 / 4];
    CCParty* GetParty();
    void OnItemRemoved(void* item);
};

// FUNCTION: 0x006A2FA0
void CCCreature::OnItemRemoved(void* item)
{
    CCCreature* creature = (CCCreature*)((char*)this - 0x440);
    if (creature->GetParty() != 0)
    {
        SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this - 0x43c);
        unsigned int id = attr->Get();
        if (!creature->GetParty()->IsInParty(id))
        {
            InventoryFlagScope scope(2);
            ((ItemPossessor*)this)->ItemPossessor::OnItemRemoved(item);
            return;
        }
    }
    ((ItemPossessor*)this)->ItemPossessor::OnItemRemoved(item);
}
