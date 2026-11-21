namespace std {
template<class T> struct vector {
    void* storage[4];
    vector() {}
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}
#define STDWSTRING_GS_BUFFER
#define LOCSTRING_DTOR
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

namespace SmartData {
class Attribute {
public:
    int value;
    int Get();
};
}

class Stub {
public:
    bool GetByte_0xC();
};

class ItemLocation;
class CCItem;

class CCItem {
public:
    char pad0[0x4e8];
    ItemLocation* location;
    char pad1[0x5f0 - 0x4ec];
    SmartData::Attribute attr5f0;
    char pad2[0x650 - 0x5f4];
    Stub stub650;
    CCItem* SplitOff(int count);
};

class ItemMove {
public:
    unsigned char success;
    ItemLocationKey key;
    CCItem* item;
    std::vector<CCItem*> displaced;
    unsigned char itemChanged;
    int count;
    LocString message;
    ItemMove();
    ~ItemMove();
};

class ItemPossessor {
public:
    virtual ~ItemPossessor();
    virtual void* FindItemByTag(void* tag) = 0;
    virtual void* TakeItemsByTag(void* outRecord, void* tag, int count);
    virtual int CountItemsByTag(void* tag);
    virtual void SendInventoryFullTelemetry(bool* added);
    virtual int unk14() = 0;
    virtual ItemLocation* GetItemLocation() = 0;
    virtual void OnItemAdded();
    virtual void OnItemRemoved(CCItem* item);
};

class CClientExoApp {
public:
    ItemPossessor* GetItemPossessorById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add(void* a, void* b);
    virtual ItemMove Remove(CCItem* item, int count);
    virtual void* RemoveByTag(void* outRecord, void* tag, int count);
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
    virtual void OnItemRemoved(void* ev);
    virtual void* CreateIterator() = 0;
    virtual void* PositionToLocation(void* outLocation, void* positionIn);
    virtual void* LocationToPosition(void* outVector, void* locationIn);
    unsigned int ownerId;

    ItemLocationKey FindItemLocationOrInvalid(void* item);
};

// FUNCTION: 0x007619E0
ItemMove ItemLocation::Remove(CCItem* item, int requestedCount)
{
    ItemMove result;
    ItemMove* out = &result;
    if (item != 0) {
        out->key = FindItemLocationOrInvalid(item);
        volatile int limitStorage = item->attr5f0.Get();
        int& limit = const_cast<int&>(limitStorage);
        if (item->stub650.GetByte_0xC()) {
            limitStorage = 0x7fffffff;
        }
        int count = requestedCount;
        if (count == -1 || count > limit) {
            count = limit;
        }
        if (count <= 0 || count >= limit) {
            RemoveItem(item);
            out->item = item;
        } else {
            out->item = item->SplitOff(count);
            out->itemChanged = 1;
        }
        if (out->item != 0) {
            out->item->location = 0;
            OnItemRemoved(out);
            ItemPossessor* p = g_clientExoApp->GetItemPossessorById(ownerId);
            if (p != 0) {
                p->OnItemRemoved(out->item);
            }
            out->count = count;
            out->success = 1;
        }
    }
    return result;
}
