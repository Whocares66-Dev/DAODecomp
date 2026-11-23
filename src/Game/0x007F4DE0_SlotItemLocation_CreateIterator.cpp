#include "SlotItemIteratorImpl.h"  // verified class header (tools/adopt.py)
class ItemLocation {
public:
    ItemLocation(const ItemLocation& o) : ownerId(o.ownerId) {}
    virtual ~ItemLocation();
    unsigned int ownerId;
};

class SlotItemLocation : public ItemLocation {
public:
    SlotItemLocation(const SlotItemLocation& source);
    virtual ~SlotItemLocation();
    virtual void* CreateIterator();
    std::map<unsigned int, void*> slots;
    unsigned int noSlot;
};

// FUNCTION: 0x007F4DE0
void* SlotItemLocation::CreateIterator()
{
    return new SlotItemIteratorImpl(&slots);
}
