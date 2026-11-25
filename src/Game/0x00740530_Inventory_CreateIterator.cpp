#include "SmartData/Attribute.h"
#include "ListItemIteratorImpl.h"  // verified class header (tools/adopt.py)

template<> std::vector<void*>::vector(size_type);
template<> __declspec(nothrow) void std::vector<void*>::_Tidy();

class ItemLocation {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool SameKey(const int& a, const int& b);
    void AppendItemsTo(void* outVector);
};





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
