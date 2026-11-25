#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"



class CCItem {
public:
    int pad0[0x600 / 4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stackingGroupId;
};

struct ItemLocationKey {
    int index;
    int group;
    int slot;
    int set;
    int field4;
    int field5;
};

class ItemLocation {
public:
    virtual ~ItemLocation() {}
    bool ContainsItemOrFalse(CCItem* item);
    int ownerId;
    static ItemLocationKey s_invalidLocation;
};

class ListItemLocation : public ItemLocation {
public:
    ECBase::ECDynArray<unsigned int> items;
    ItemLocationKey* FindItemLocation(ItemLocationKey* out, CCItem* item);
};

// FUNCTION: 0x007CAA00
ItemLocationKey* ListItemLocation::FindItemLocation(ItemLocationKey* out, CCItem* item)
{
    int group;
    int idx;
    CCItem* saved = item;
    if (ContainsItemOrFalse(item)) {
        item = saved;
        idx = items.IndexOf((unsigned int&)item);
        group = saved->stackingGroupId.Get();
        volatile ItemLocationKey* key = out;
        key->group = group;
        key->index = idx;
        key->slot = 0xff;
        key->set = -1;
        key->field4 = -1;
        key->field5 = -1;
        return out;
    }
    *out = ItemLocation::s_invalidLocation;
    return out;
}
