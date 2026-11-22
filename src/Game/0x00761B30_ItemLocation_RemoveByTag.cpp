namespace std {
template<class T> struct vector {
    void* storage[4];
    vector() {}
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    void push_back(void* value);
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
    int unk[1];
};
}

#define STDWSTRING_GS_BUFFER
#include <LocString.h>

struct KeyHead {
    int index;
    int group;
    KeyHead() { index = 0; group = 0; }
};
struct KeyTail {
    int slot;
    int set;
    int field10;
    int field14;
    KeyTail() { slot = 0xff; set = -1; field10 = -1; field14 = -1; }
};
struct ItemLocationKey {
    KeyHead head;
    KeyTail tail;
};

class CCItem {
public:
    int pad0[0x2e];
    ECBase::ECString name;
};

class ItemMove {
public:
    bool success;
    ItemLocationKey key;
    CCItem* item;
    std::vector<CCItem*> displaced;
    unsigned char itemChanged;
    int count;
    LocString message;
    ItemMove();
    ~ItemMove();
};

class ItemContainer;

class ItemIterator {
public:
    virtual ~ItemIterator();
    virtual void Next();
    virtual void unk08();
    virtual bool IsValid();
    virtual CCItem* Current();
};

class ItemIteratorHandle {
public:
    ItemIteratorHandle(ItemContainer* container);
    ~ItemIteratorHandle();
    ItemIterator* handle;
    __forceinline CCItem* Current() { return handle ? handle->Current() : 0; }
    __forceinline bool Valid() { return handle && handle->IsValid(); }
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

// FUNCTION: 0x00761B30
ItemMove ItemLocation::RemoveByTag(const ECBase::ECString& tag, int count)
{
    bool noLimit = count == -1;
    int remaining = noLimit ? 0x7fffffff : count;
    ItemMove out;
    out.count = 0;
    {
        ItemIteratorHandle iter((ItemContainer*)this);
        while (iter.Valid()) {
            if (!noLimit && out.count >= count) break;
            if (iter.Current() != 0) {
                CCItem* a = (CCItem*)(iter.handle ? iter.handle->Current() : 0);
                if (a->name == tag) {
                    CCItem* item;
                    if (iter.handle) iter.handle->Current();
                    item = iter.handle ? iter.handle->Current() : 0;
                    ItemMove m = Remove(item, remaining);
                    if (m.success) {
                        out.displaced.push_back(&m.item);
                        out.count += m.count;
                        remaining -= m.count;
                    }
                }
            }
            if (iter.handle) iter.handle->Next();
        }
    }
    out.success = noLimit || remaining == 0;
    return out;
}









