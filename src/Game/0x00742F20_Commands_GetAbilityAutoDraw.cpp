#include "SmartData/Attribute.h"
#include <windows.h>
#include "CRules.h"  // verified class header (tools/adopt.py)

#include "SlotItemLocation.h"


class AttrHolder {
public:
    char pad0[0x24];
    SlotItemLocation loc;
};





extern CRules* g_rules;

class Commands {
public:
    static int __stdcall GetAbilityAutoDraw(void* creature, int ability);
};

// FUNCTION: 0x00742F20
int __stdcall Commands::GetAbilityAutoDraw(void* creature, int ability)
{
    int out[2] = { 0, 0 };
    SmartData::Attribute<AttrHolder*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<AttrHolder*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)creature + 0xbe0);
    AttrHolder* h = attr->Get();
    void* iVar1 = h->loc.ItemIn(0);
    if (iVar1 != 0) {
        g_rules->GetInt(6, *(unsigned short*)((char*)iVar1 + 0x464), 0x12a02374, &out[1]);
    }
    if (out[1] == 5) {
        creature = 0;
        g_rules->GetInt(1, ability, 0xe1a8f4ea, (int*)&creature);
        if (creature == (void*)2) {
            return 1;
        }
    }
    else {
        g_rules->GetInt(1, ability, 0xe35112c1, &out[0]);
    }
    return out[0];
}
