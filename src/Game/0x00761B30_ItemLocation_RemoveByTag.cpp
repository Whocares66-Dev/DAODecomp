// Keep the legacy LocString string ABI separate from the native string
// specialization used by ECString.
#include "ItemLocation.h"
#define wstring NativeWString
#include <ECBase/ECString.h>
#undef wstring
// The movement header's legacy container and location declarations have
// distinct names from the standard container and the full location below.
#define vector ItemMoveVector
#define ItemLocation ItemMoveLocation
#include <ItemMove.h>
#undef ItemLocation
#undef vector
#include <ItemIteratorHandle.h>

class RemovalIterator : public ItemIterator {
public:
    virtual void Next();
    virtual void unk08();
    virtual bool IsValid();
    virtual CCItem* Current();
};
__forceinline CCItem* Current(ItemIteratorHandle& iter) { return iter.handle ? ((RemovalIterator*)iter.handle)->Current() : 0; }
__forceinline bool Valid(ItemIteratorHandle& iter) { return iter.handle && ((RemovalIterator*)iter.handle)->IsValid(); }
struct DisplacedItems : std::ItemMoveVector<CCItem*> {
    void push_back(void* value);
};


// FUNCTION: 0x00761B30
ItemMove ItemLocation::RemoveByTag(const ECBase::ECString& tag, int count)
{
    bool noLimit = count == -1;
    int remaining = noLimit ? 0x7fffffff : count;
    ItemMove out;
    out.count = 0;
    {
        ItemIteratorHandle iter((ItemContainer*)this);
        while (Valid(iter)) {
            if (!noLimit && out.count >= count) break;
            if (Current(iter) != 0) {
                CCItem* a = (CCItem*)(iter.handle ? ((RemovalIterator*)iter.handle)->Current() : 0);
                if (*(ECBase::ECString*)((char*)a + 0xb8) == tag) {
                    CCItem* item;
                    if (iter.handle) ((RemovalIterator*)iter.handle)->Current();
                    item = iter.handle ? ((RemovalIterator*)iter.handle)->Current() : 0;
                    ItemMove m = Remove(item, remaining);
                    if (m.success) {
                        ((DisplacedItems*)&out.displaced)->push_back(&m.item);
                        out.count += m.count;
                        remaining -= m.count;
                    }
                }
            }
            if (iter.handle) ((RemovalIterator*)iter.handle)->Next();
        }
    }
    *(bool*)&out.success = noLimit || remaining == 0;
    return out;
}
