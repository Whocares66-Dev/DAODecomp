#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"


namespace Gff4 {
}

class ItemLocation {
public:
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
};

class ListItemLocation : public ItemLocation {
public:
    virtual void SaveItemList(void* blockRef, unsigned int arg);
    int pad0[9];                      // +0x04..+0x27
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> maxItems;    // +0x28
};

// FUNCTION: 0x007CA810
void ListItemLocation::SaveItemList(void* blockRef, unsigned int arg)
{
    if (*(int*)blockRef != 0) {
        ItemLocation::SaveItemList(blockRef, arg);
        int value = maxItems.Get();
        ((Gff4::BlockRef*)blockRef)->SetInt32(0x3f62, &value);
    }
}
