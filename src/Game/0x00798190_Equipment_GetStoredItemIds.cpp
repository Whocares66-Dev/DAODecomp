extern "C" void _invalid_parameter_noinfo();

namespace std
{
template <class T> class vector
{
  public:
    int unk0;
    T *_Myfirst;
    T *_Mylast;
    T *_Myend;
    struct iterator
    {
        vector *container;
        T *ptr;
    };
    unsigned size() const
    {
        return _Myfirst == 0 ? 0 : _Mylast - _Myfirst;
    }
    unsigned capacity() const
    {
        return _Myfirst == 0 ? 0 : _Myend - _Myfirst;
    }
    __forceinline T &operator[](unsigned i)
    {
        if (i >= size())
            _invalid_parameter_noinfo();
        return _Myfirst[i];
    }
    iterator insert(iterator where, const T &value);
    __forceinline iterator end()
    {
        T *last = _Mylast;
        if (_Myfirst > last)
            _invalid_parameter_noinfo();
        iterator it = {this, last};
        return it;
    }
    __forceinline void push_back(const T &value)
    {
        if (size() < capacity())
        {
            T *last = _Mylast;
            *last = value;
            _Mylast = last + 1;
        }
        else
        {
            insert(end(), value);
        }
    }
};
} // namespace std

#include "DirtyFlaggable.h"

namespace SmartData
{
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template <class T, class Lookup = NoMemberLookup, class Storage = InternalStorage,
          class Notification = ObserverNotification>
class Attribute
{
  public:
    T Get();
};
} // namespace SmartData

class CCItem
{
  public:
    int unk0;
    SmartData::Attribute<unsigned> objectId;
};
class ItemLocation
{
  public:
    virtual ~ItemLocation();
    virtual void Add();
    virtual void *Remove(void *, void *, int);
    virtual void *RemoveByTag(void *, void *, int);
    virtual void SaveItemList(void *, unsigned);
    virtual void SaveEmptyItemList(void *, unsigned);
    virtual void LoadItemList(void *, unsigned);
    virtual void vf1C();
    virtual bool SameKey(void *, void *);
    virtual CCItem *GetItemByIndex(unsigned index);
    unsigned ownerId;
};
class SlotItemLocation : public ItemLocation
{
  public:
    int unk8, unkC;
    int count;
    int unk14[3];
};
class EquipmentSet : public SlotItemLocation
{
};

namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    static T s_default;
    __forceinline T &operator[](unsigned i)
    {
        if (i < this->size())
            return std::vector<T>::operator[](i);
        return s_default;
    }
};
} // namespace ECBase

class Equipment : public ItemLocation, public DirtyFlaggable
{
  public:
    int pad10[13];
    ECBase::ECDynArray<EquipmentSet> weaponSets;
    void GetStoredItemIds(std::vector<unsigned> &ids);
};

// FUNCTION: 0x00798190
void Equipment::GetStoredItemIds(std::vector<unsigned> &ids)
{
    int setCount = weaponSets.size();
    for (int setIndex = 0; setIndex < setCount; ++setIndex)
    {
        int slotCount = weaponSets[setIndex].count;
        for (int slot = 0; slot < slotCount; ++slot)
        {
            CCItem *item = weaponSets[setIndex].GetItemByIndex(slot);
            if (item != 0)
            {
                ids.push_back(item->objectId.Get());
            }
        }
    }
}
