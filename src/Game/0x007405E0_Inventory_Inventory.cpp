// Candidate for 0x007405E0 Inventory::Inventory.

namespace std {
template<class T> class vector {
public:
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace SmartData {
struct NoMemberLookup;
struct IndexedMemberLookup;
struct IndexedPointerMemberLookup;
struct PointerMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template<class T> struct AttrDtor { };
template<class T, class L, class S, class O, int N = 4>
class Attribute : public AttrDtor<T> {
public:
    Attribute(const T& v) throw();
    ~Attribute() {}
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50();
    virtual void Set(T v);
    T Get();
    int pad[N];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    ECDynArray(unsigned int count);
    std::vector<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 4> > items;
};
}

namespace SmartData {
template<class T> struct AttrDtor<ECBase::ECDynArray<T> > { ~AttrDtor() {} };
template<class T, class L, class S, class O, int N>
class Attribute<ECBase::ECDynArray<T>, L, S, O, N> {
public:
    Attribute(const ECBase::ECDynArray<T>& v);
    ~Attribute() {}
    virtual void vf00();
    int pad[N];
};
}
class Backpack {
public:
    Backpack(unsigned int owner, unsigned int arg2, unsigned int arg3);
    virtual ~Backpack();
    virtual void vf04(); virtual void vf08(); virtual void vf0C();
    int pad[19];  // size 0x50
};

class PlotItems {
public:
    PlotItems(unsigned int owner);
    virtual ~PlotItems();
    virtual void vf04(); virtual void vf08(); virtual void vf0C();
    int pad[19];  // size 0x50
};

class Money {
public:
    Money(int arg1);
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual ~Money();
    int pad[40];  // size 0xa4
};

class ItemLocation {
public:
    ItemLocation(unsigned int ownerId);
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
    Inventory(unsigned int ownerId, int arg2, int arg3);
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
    SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 3> backpack;  // +0x8
    SmartData::Attribute<PlotItems*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 3> plotItems;  // +0x18
    SmartData::Attribute<Money*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 3> money;  // +0x28
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 4> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 6> craftingRecipes;  // +0x38
};

// FUNCTION: 0x007405E0
Inventory::Inventory(unsigned int ownerId, int arg2, int arg3)
    : ItemLocation(ownerId),
      backpack((Backpack*)0),
      plotItems((PlotItems*)0),
      money((Money*)0),
      craftingRecipes(ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 4> >(0))
{
    Inventory* self = this;
    self->backpack.Set(new Backpack(ownerId, arg2, arg3));
    self->plotItems.Set(new PlotItems(ownerId));
    self->money.Set(new Money(ownerId));
}




