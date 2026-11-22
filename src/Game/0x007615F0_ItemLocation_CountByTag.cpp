#include "ECBase/ECString.h"
#include "ItemIteratorHandle.h"

namespace SmartData { class Attribute { public: int Get(); }; }
class CCItem {
public:
    bool IsStackable();
    char pad0[0xb8];
    ECBase::ECString name;
    char pad1[0x5f0 - 0xb8 - sizeof(ECBase::ECString)];
    SmartData::Attribute stackSize;
};
// Item containers expose these additional iterator slots after the base destructor.
class ItemCursor : public ItemIterator {
public:
    virtual void Advance();
    virtual void vf08();
    virtual bool HasCurrent();
    virtual CCItem* Current();
};
static __forceinline bool Valid(ItemIteratorHandle& it) {
    return it.handle && static_cast<ItemCursor*>(it.handle)->HasCurrent();
}
static __forceinline CCItem* Current(ItemIteratorHandle& it) {
    return it.handle ? static_cast<ItemCursor*>(it.handle)->Current() : 0;
}
static __forceinline void Next(ItemIteratorHandle& it) {
    if (it.handle) static_cast<ItemCursor*>(it.handle)->Advance();
}
class ItemLocation {
public:
    int CountByTag(const ECBase::ECString& tag);
};
// FUNCTION: 0x007615F0
int ItemLocation::CountByTag(const ECBase::ECString& tag)
{
    int count = 0;
    ItemIteratorHandle it((ItemContainer*)this);
    while (Valid(it)) {
        CCItem* item = Current(it);
        if (item && item->name == tag) {
            if (item->IsStackable())
                count += item->stackSize.Get();
            else
                count++;
        }
        Next(it);
    }
    return count;
}
