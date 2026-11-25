// Candidate for 0x00740200 Inventory::~Inventory. Check: python tools/daocheck.py <this file>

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
    T Get();
    ~Attribute();
    int pad[N];
};
}

namespace ECBase {
template<class T> class ECDynArray;
}

class Backpack {
public:
    virtual ~Backpack();
    virtual void vf04(); virtual void vf08(); virtual void vf0C();
};

class PlotItems {
public:
    virtual ~PlotItems();
    virtual void vf04(); virtual void vf08(); virtual void vf0C();
};

class Money {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual ~Money();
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
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 7> craftingRecipes;  // +0x38
};

// FUNCTION: 0x00740200
Inventory::~Inventory()
{
    delete backpack.Get();
    delete plotItems.Get();
    delete money.Get();
}
