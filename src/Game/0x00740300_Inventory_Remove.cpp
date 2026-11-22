// Candidate for 0x00740300 Inventory::Remove.

#define STDWSTRING_GS_BUFFER
#include "ItemMove.h"

class Money {
public:
    void Subtract(int amount);
};

class Item;

// Inventory's polymorphic holder interface (the ItemLocation header only
// exposes its static move helper).
class InventoryItemLocation {
public:
    virtual ~InventoryItemLocation();
    virtual void Add();
    virtual ItemMove Remove(Item* item, int count);
};

namespace SmartData {
template<class T>
class Attribute {
public:
    __declspec(noinline) const T& Get() const { return *(T*)((char*)this + 0xc); }
    int pad[4];
};
}

class Item {
public:
    char pad0[0x2c4];
    unsigned char isPlot;
    char pad2c5[0x19f];
    unsigned short type;
    inline unsigned short GetType() const { return type; }
};

class Inventory {
public:
    int pad0[2];
    SmartData::Attribute<InventoryItemLocation*> backpack;
    SmartData::Attribute<InventoryItemLocation*> plotItems;
    SmartData::Attribute<Money*> money;
    ItemMove Remove(Item* item, int count);
};

// FUNCTION: 0x00740300
ItemMove Inventory::Remove(Item* item, int count)
{
    ItemMove result;
    if (item != 0) {
        if (item->isPlot != 0) {
            result = (void*)&plotItems.Get()->Remove(item, count);
        }
        else if (item->GetType() == 0x11) {
            money.Get()->Subtract(count);
            result.item = reinterpret_cast<CCItem*>(item);
            result.success = 1;
            result.itemChanged = 1;
        }
        else {
            result = (void*)&backpack.Get()->Remove(item, count);
        }
    }
    return result;
}
