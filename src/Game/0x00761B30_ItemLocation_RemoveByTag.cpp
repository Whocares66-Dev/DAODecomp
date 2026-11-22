// Keep the legacy LocString string ABI separate from the native string
// specialization used by ECString.
#define wstring NativeWString
#include <ECBase/ECString.h>
#undef wstring
#define STDWSTRING_GS_BUFFER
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

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add(void* a, void* b);
    virtual ItemMove Remove(CCItem* item, int count);
    virtual ItemMove RemoveByTag(const ECBase::ECString& tag, int count);
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void* save_struct, unsigned int field_id);
    virtual void LoadItemList(void* structReader, unsigned int listId);
    virtual void vf1C() = 0;
    virtual void SameKey() = 0;
    virtual unsigned int GetItemByIndex(unsigned int index) = 0;
    virtual void ReAddItem(void* item);
    virtual int GetSortMode();
    virtual bool CanAdd(void* item, void* location);
    virtual bool CanRemove(void* item);
    virtual void InsertItem(void* item, void* location) = 0;
    virtual void RemoveItem(void* item) = 0;
    virtual int GetItemCount() = 0;
    virtual bool ContainsItem(unsigned int itemId) = 0;
    virtual void* GetItemAtLocation(void* location) = 0;
    virtual void* FindItemLocation(void* out, void* item) = 0;
    virtual void* FindLocationFor(void* outLocation, void* item) = 0;
    virtual void OnItemAdded();
    virtual void OnItemRemoved();
    virtual void* CreateIterator() = 0;
    virtual void* PositionToLocation(void* outLocation, void* positionIn);
    virtual void* LocationToPosition(void* outVector, void* locationIn);
    unsigned int ownerId;

    void* RemoveByTagImpl(void* outRecord, void* tag, int count);
};

#pragma strict_gs_check(off)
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
