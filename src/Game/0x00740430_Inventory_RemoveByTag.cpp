#define STDWSTRING_GS_BUFFER
#include "ItemMove.h"

// The shared ItemLocation declaration only exposes its static operation.
// Inventory locations also have this polymorphic interface.
class InventoryLocation : public ItemLocation {
public:
    virtual ~InventoryLocation();
    virtual void Add();
    virtual ItemMove Remove(void* item, int count);
    virtual ItemMove RemoveByTag(void* tag, int count);
    int ownerId;
};

// Out-of-line vector operation not exposed by the shared declaration.
struct DisplacedItemsOperations : std::vector<CCItem*> {
    void append(const std::vector<CCItem*>& other);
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
    ItemMove result = backpack->RemoveByTag(tag, count);
    if (!result.success || count == -1) {
        ItemMove more = plotItems->RemoveByTag(tag, count);
        static_cast<DisplacedItemsOperations&>(result.displaced).append(more.displaced);
        result.success |= more.success;
    }
    return result;
}
