#include "ItemIteratorHandle.h"
class ItemContainer;
class ItemLocation;
class CCItem;
class Stub;

namespace Gff4 {
class BlockRef {
public:
    void* a;
    int unk4;
    int unk8;
    BlockRef* GetStructListField(BlockRef* out, unsigned int id);
    void* GetStructListElement(void* out, unsigned int index);
    void ResizeList(unsigned int count);
    void SetVector3(unsigned int label, void* value);
};
}

class Stub {
public:
    bool GetByte_0xC();
};

class CCItem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SaveToBlock(void* out);
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

class ItemIteratorImpl : public ItemIterator {
public:
    virtual void Next();
    virtual void vf08();
    virtual bool IsValid();
    virtual CCItem* Current();
};

__forceinline bool IteratorValid(const ItemIteratorHandle& it) {
    return it.handle != 0 && ((ItemIteratorImpl*)it.handle)->IsValid();
}

struct ItemLocationKey {
    int pad[6];
};

__declspec(align(16)) struct PosBuf {
    int v[4];
};

namespace std {
template<class T> class vector {
public:
    explicit vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk0;
    T* first;
    T* last;
    T* end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    void push_back(const T& value);
};
}

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add(void* a, void* b);
    virtual void* Remove(void* outRecord, void* item, int count);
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

    ItemLocationKey FindItemLocationOrInvalid(void* item);
};

// FUNCTION: 0x00761D10
void ItemLocation::SaveItemList(void* structBuilder, unsigned int listId)
{
    PosBuf pos;
    Gff4::BlockRef* sb = (Gff4::BlockRef*)structBuilder;
    if (sb->a != 0) {
        Gff4::BlockRef list;
        sb->GetStructListField(&list, listId);
        if (list.a != 0) {
            std::vector<CCItem*> items(0);
            {
                // iterator

                ItemIteratorHandle it((ItemContainer*)this);
                while (IteratorValid(it)) {
                    if (it.handle == 0) break;
                    CCItem* item = ((ItemIteratorImpl*)it.handle)->Current();
                    if (item != 0) {
                        if (!((Stub*)((char*)item + 0x5d0))->GetByte_0xC()) {
                            items.push_back(item);
                        }
                    }
                    if (it.handle == 0) break;
                    ((ItemIteratorImpl*)it.handle)->Next();
                }
            }
            list.ResizeList(items.size());
            for (unsigned int i = 0; i < items.size(); ++i) {
                Gff4::BlockRef elem;
                list.GetStructListElement(&elem, i);
                CCItem** p;
                if (items.first == 0 || !(i < items.size())) {
                    p = &ECBase::ECDynArray<CCItem*>::s_default;
                } else {
                    p = &items.first[i];
                }
                CCItem* item = *p;
                item->SaveToBlock(&elem);
                ItemLocationKey key = FindItemLocationOrInvalid(item);
                LocationToPosition(&pos, &key);
                elem.SetVector3(4, &pos);
            }
        }
    }
}
