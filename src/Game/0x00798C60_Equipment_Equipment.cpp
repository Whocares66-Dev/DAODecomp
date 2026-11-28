#include "DirtyFlaggable.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <windows.h>

class CCCreature;

namespace SmartData
{
struct NoMemberLookup
{
};
struct InternalStorage
{
};
struct ObserverNotification
{
};
template <class T, class L, class S, class N> class Attribute
{
  public:
    Attribute(const T &value) throw();
    ~Attribute();
    T Get();
    int pad[4];
};
} // namespace SmartData

typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    AttrU;

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    static T s_default;
};
} // namespace ECBase

namespace std
{
template <class T> class vector
{
  public:
    int pad;
    T *begin;
    T *end;
    int cap;
    vector(unsigned int count);
    void resize(unsigned int count);
    void push_back(const T &v);
    unsigned int size() const
    {
        return begin == 0 ? 0 : (unsigned int)(end - begin);
    }
    __forceinline T &operator[](unsigned int i)
    {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return begin[i];
    }
    __forceinline T *At(unsigned int i)
    {
        if (i < size())
            return &(*this)[i];
        return &ECBase::ECDynArray<T>::s_default;
    }
    ~vector();
};
} // namespace std

class SlotItemLocation
{
  public:
    SlotItemLocation(void *owner, unsigned int invalidSlot);
    ~SlotItemLocation();
    int AddSlot(unsigned int slot);
    int pad[8];
};

struct EquipmentSet
{
    int pad[8];
    void SetDword_0x4(void *v);
};

class ItemLocation
{
  public:
    ItemLocation(unsigned int ownerId);
    virtual ~ItemLocation();
    virtual void Add();
    virtual void *Remove(void *outRecord, void *item, int count);
    virtual void *RemoveByTag(void *outRecord, void *tag, int count);
    virtual void SaveItemList(void *structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void *saveStruct, unsigned int fieldId);
    virtual void LoadItemList(void *structReader, unsigned int listId);
    virtual void vf1C() = 0;
    virtual bool SameKey(void *a, void *b) = 0;
    virtual void *GetItemByIndex(int index) = 0;
    virtual void ReAddItem(void *item);
    virtual int GetSortMode();
    virtual bool CanAdd(void *item, void *location);
    virtual bool CanRemove(void *item);
    virtual void AddAt(void *item, void *location) = 0;
    virtual void RemoveItem(void *item) = 0;
    virtual void GetItemCount() = 0;
    virtual bool ContainsItem(void *item) = 0;
    virtual void *GetItemAt(void *location) = 0;
    virtual void *FindItemLocation(void *out, void *item) = 0;
    virtual void *FindLocationFor(void *out, void *item) = 0;
    virtual void OnItemAdded();
    virtual void OnItemRemoved(void *ev);
    virtual void *CreateIterator() = 0;
    virtual void *PositionToLocation(void *out, void *position);
    virtual void *LocationToPosition(void *out, void *location);
    unsigned int ownerId;
};

inline DirtyFlaggable::DirtyFlaggable() : dirty(false)
{
    DirtyFlaggable *self = this;
    reinterpret_cast<std::vector<DirtyFlaggable *> &>(s_registry).push_back(self);
}

class Equipment : public ItemLocation, public DirtyFlaggable
{
  public:
    Equipment(CCCreature *ownerObj);
    static __forceinline void *OwnerId(CCCreature *o)
    {
        void *id = (void *)((AttrU *)((char *)o + 4))->Get();
        return id;
    }
    virtual ~Equipment();
    virtual void vf1C();
    virtual bool SameKey(void *a, void *b);
    virtual void *GetItemByIndex(int index);
    virtual bool CanAdd(void *item, void *locationRecord);
    virtual void AddAt(void *item, void *record);
    virtual void RemoveItem(void *item);
    virtual void GetItemCount();
    virtual bool ContainsItem(void *item);
    virtual void *GetItemAt(void *locationRecord);
    virtual void *FindItemLocation(void *outRecord, void *item);
    virtual void *FindLocationFor(void *outRecord, void *item);
    virtual void OnItemAdded();
    virtual void OnItemRemoved(void *ev);
    virtual void *CreateIterator();
    virtual void *PositionToLocation(void *outLocation, void *position);
    virtual void *LocationToPosition(void *outPosition, void *location);
    virtual void Save(void *saveStruct);
    virtual void Load(void *saveStruct);

    AttrU activeWeaponSet;
    CCCreature *owner;
    SlotItemLocation slots;
    std::vector<EquipmentSet> weaponSets;
    bool switching;
};

// FUNCTION: 0x00798C60
Equipment::Equipment(CCCreature *ownerObj)
    : ItemLocation(((AttrU *)((char *)ownerObj + 4))->Get()), activeWeaponSet(0u), owner(ownerObj),
      slots(OwnerId(ownerObj), 0xff), weaponSets(0), switching(false)
{
    AttrU *attr = (AttrU *)((char *)ownerObj + 4);
    unsigned int i = 0;
    do
    {
        slots.AddSlot(i);
        ++i;
    } while (i < 20);
    weaponSets.resize(2);
    std::vector<EquipmentSet> *ws = &weaponSets;
    int j = 0;
    do
    {
        void *v = (void *)attr->Get();
        ws->At(j)->SetDword_0x4(v);
        ++j;
    } while (j < 2);
}
