#include "SmartData/Attribute.h"
#include "ListItemIteratorImpl.h"  // verified class header (tools/adopt.py)
#include "ItemLocation.h"

template<> std::vector<void*>::vector(size_type);
template<> __declspec(nothrow) void std::vector<void*>::_Tidy();







class Inventory {
public:
    int pad0[2];
    SmartData::Attribute<ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ItemLocation_data;
    SmartData::Attribute<ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> plotItems;
    void* CreateIterator();
};

// FUNCTION: 0x00740530
void* Inventory::CreateIterator()
{
    std::vector<void*> items(0);
    ItemLocation_data.Get()->AppendItemsTo(&items);
    plotItems.Get()->AppendItemsTo(&items);
    return new ListItemIteratorImpl(&items);
}
