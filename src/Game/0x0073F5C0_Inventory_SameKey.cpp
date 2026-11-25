#include "SmartData/Attribute.h"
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
};



class Inventory {
public:
    int pad0[2];
    SmartData::Attribute<ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ItemLocation_data;
    bool SameKey(const int& a, const int& b);
};

// FUNCTION: 0x0073F5C0
bool Inventory::SameKey(const int& a, const int& b)
{
    return ItemLocation_data.Get()->SameKey(a, b);
}
