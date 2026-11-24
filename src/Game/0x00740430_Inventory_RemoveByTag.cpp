#include "ItemMove.h"

class InventoryLocation : public ItemLocation {
};

class Backpack : public InventoryLocation {};
class PlotItems : public InventoryLocation {};

namespace SmartData {
template<class T> class Attribute {
public:
    int raw[3];
    T value;
    __declspec(noinline) T* GetAddress() { return &value; }
    T operator->() { return *GetAddress(); }
};
}

class Inventory : public InventoryLocation {
public:
    SmartData::Attribute<Backpack*> backpack;     // +0x8
    SmartData::Attribute<PlotItems*> plotItems;   // +0x18
    ItemMove RemoveByTag(void* tag, int count);
};

// FUNCTION: 0x00740430
ItemMove Inventory::RemoveByTag(void* tag, int count)
{
    ItemMove result = backpack->RemoveByTag(*static_cast<const ECBase::ECString*>(tag), count);
    if (!result.success || count == -1) {
        ItemMove more = plotItems->RemoveByTag(*static_cast<const ECBase::ECString*>(tag), count);
        result.displaced.append(&more.displaced);
        result.success |= more.success;
    }
    return result;
}
