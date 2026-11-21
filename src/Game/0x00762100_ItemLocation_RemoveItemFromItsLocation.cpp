class ItemLocation;
class CCItem { public: int pad0[0x4e8/4]; ItemLocation* location; };
namespace std {
template<class T> struct vector {
    void* storage[4];
    vector() {}
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    void push_back(T const& value);
};
}

#define STDWSTRING_GS_BUFFER
#define LOCSTRING_DTOR
#include <LocString.h>

struct ItemLocationKey {
    int f[6];
};

class CCItem;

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
    ItemMove& operator=(const ItemMove& other);
};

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
    virtual void OnItemRemoved();
    virtual void* CreateIterator() = 0;
    virtual void* PositionToLocation(void* outLocation, void* positionIn);
    virtual void* LocationToPosition(void* outVector, void* locationIn);
    unsigned int ownerId;

    bool CanRemoveChecked(void* item);
    static ItemMove RemoveItemFromItsLocation(CCItem* item, int count);
};

// FUNCTION: 0x00762100
ItemMove ItemLocation::RemoveItemFromItsLocation(CCItem* item, int count)
{
    ItemMove result;
    result.item = item;
    if (item != 0) {
        ItemLocation* loc = item->location;
        if (loc != 0) {
            if (loc->CanRemoveChecked(item)) {
                result.operator=(loc->Remove(item, count));
            }
        } else {
            result.success = 1;
            result.item = item;
        }
    }
    return result;
}
