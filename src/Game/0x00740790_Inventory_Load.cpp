// Candidate for 0x00740790 Inventory::Load.

namespace SmartData {
struct NoMemberLookup;
struct IndexedMemberLookup;
struct IndexedPointerMemberLookup;
struct PointerMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template<class T, class L, class S, class O, int N = 4>
class Attribute {
public:
    Attribute(const T& v);
    T Get();
    ~Attribute();
    int pad[N];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(bool freeMemory);
    int IndexOf(const void* value);
};
}

namespace std {
template<class T> class vector {
public:
    void push_back(const T& value);
};
}

namespace Gff4 {
class BlockRef {
public:
    bool HasField(unsigned int id);
    void GetStructFieldRef(void* outBlockRef, unsigned int fieldId);
    unsigned int GetListCount();
    unsigned int GetListElementDword(int n);
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttr;

class Backpack {
public:
    virtual ~Backpack();
    virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void Load(void* saveStruct);
};

class PlotItems {
public:
    virtual ~PlotItems();
    virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void Load(void* saveStruct);
};

class Money {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual ~Money();
    virtual void vf14(); virtual void vf18();
    virtual void Load(void* saveStruct);
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add();
    virtual void* Remove(void* outRecord, void* item, int count);
    virtual void* RemoveByTag(void* outRecord, void* tag, int count);
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void* save_struct, unsigned int field_id);
    virtual void LoadItemList(void* structReader, unsigned int listId);
    virtual void vf1C();
    virtual bool SameKey(const int& a, const int& b);
    virtual void* GetItemByIndex(unsigned int index);
    virtual void ReAddItem(void* item);
    virtual int GetSortMode();
    virtual unsigned char CanAdd(void* item, void* location);
    virtual unsigned char CanRemove(void* item);
    virtual void InsertItem(void* item, void* location);
    virtual void RemoveItem(void* item);
    virtual int GetItemCount();
    virtual unsigned char ContainsItem(void* item);
    virtual void* GetItemAt(void* record);
    virtual void* FindItemLocation(void* out, void* item);
    virtual void* FindLocationFor(void* out, void* item);
    virtual void OnItemAdded();
    virtual void OnItemRemoved();
    virtual void* CreateIterator();
    virtual void* PositionToLocation(void* outLocation, void* positionIn);
    virtual void* LocationToPosition(void* outVector, void* locationIn);
    int ownerId;  // +0x4
};

class Inventory : public ItemLocation {
public:
    virtual ~Inventory();
    virtual void Add();
    virtual void* Remove(void* result, void* item, int count);
    virtual void* RemoveByTag(void* result, void* tag, int count);
    virtual void vf1C();
    virtual bool SameKey(const int& a, const int& b);
    virtual void* GetItemByIndex(unsigned int index);
    virtual unsigned char CanAdd(void* item, void* slot);
    virtual unsigned char CanRemove(void* item);
    virtual void InsertItem(void* item, void* location);
    virtual void RemoveItem(void* item);
    virtual int GetItemCount();
    virtual unsigned char ContainsItem(void* item);
    virtual void* GetItemAt(void* record);
    virtual void* FindItemLocation(void* out, void* item);
    virtual void* FindLocationFor(void* out, void* item);
    virtual void* CreateIterator();
    virtual void Save(void* structure);
    virtual void SaveEmpty(void* structure);
    virtual void Load(void* saveStruct);
    SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 4> backpack;  // +0x8
    SmartData::Attribute<PlotItems*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 4> plotItems;  // +0x18
    SmartData::Attribute<Money*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 4> money;  // +0x28
    SmartData::Attribute<ECBase::ECDynArray<IntAttr>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 7> craftingRecipes;  // +0x38
};

// FUNCTION: 0x00740790
void Inventory::Load(void* saveStruct)
{
    backpack.Get()->Load(saveStruct);
    plotItems.Get()->Load(saveStruct);
    money.Get()->Load(saveStruct);
    Gff4::BlockRef* ref = (Gff4::BlockRef*)saveStruct;
    if (ref->HasField(0x3f63)) {
        int sub[3];
        ref->GetStructFieldRef(sub, 0x3f63);
        if (sub[0] != 0) {
            Gff4::BlockRef* list = (Gff4::BlockRef*)sub;
            ECBase::ECDynArray<IntAttr>* arr = (ECBase::ECDynArray<IntAttr>*)((Stub*)&craftingRecipes)->GetAddress_0xC();
            arr->Clear(false);
            unsigned int count = list->GetListCount();
            unsigned int n = 0;
            if (count > 0) {
                do {
                    {
                        int value = list->GetListElementDword(n);
                        IntAttr attr(value);
                        if (arr->IndexOf(&attr) == -1) {
                            ((std::vector<IntAttr>*)arr)->push_back(attr);
                        }
                    }
                    n = n + 1;
                } while (n < count);
            }
        }
    }
}
