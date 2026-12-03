#include "SlotItemLocation.h"

#include "CCItem.h"
#include "Math/Vector3.h"
#include "SlotItemIteratorImpl.h"
#include "dao_vc8_intrin.h"

typedef Map<unsigned int, CCItem *> SlotMap;
typedef SlotMap::Tree SlotEntries;
typedef SlotEntries::_Mybase SlotTree;

template __declspec(noinline) void SlotTree::clear();
template __declspec(noinline) SlotTree::iterator SlotTree::erase(SlotTree::iterator, SlotTree::iterator);
// FUNCTION: 0x007F4F60 std::_Tree<std::_Tmap_traits<unsigned int,CCItem *,std::less<unsigned int>,std::allocator<std::pair<unsigned int const ,CCItem *> >,0> >::find
template __declspec(noinline) SlotTree::iterator SlotTree::find(const SlotTree::key_type &);

struct SlotSearch
{
    SlotEntries::const_iterator it;
    bool valid;
};

static __forceinline CCItem *const &CurrentItem(const SlotSearch &current, const SlotItemLocation *owner)
{
    return current.valid ? current.it->second : owner->slots.defaultValue;
}

static __forceinline const unsigned int &CurrentSlot(const SlotSearch &current, const SlotItemLocation *owner)
{
    return current.valid ? current.it->first : owner->slots.key;
}

// FUNCTION: 0x00797420
ItemLocationKey SlotItemLocation::PositionToLocation(void *position)
{
    const Vector3 &point = *static_cast<const Vector3 *>(position);
    unsigned int slot = static_cast<unsigned int>(point.x);
    unsigned int set = static_cast<unsigned int>(point.y);
    return ItemLocationKey(0, 0, ItemLocationKeySlotSet(slot, set));
}

// FUNCTION: 0x00797490
void *SlotItemLocation::LocationToPosition(void *outPosition, void *record)
{
    Vector3 *__restrict out = static_cast<Vector3 *>(outPosition);
    const ItemLocationKey &location = *static_cast<const ItemLocationKey *>(record);
    out->x = static_cast<float>(location.slot);
    unsigned int set = location.set;
    out->y = static_cast<float>(set);
    out->z = 0.0f;
    return outPosition;
}

// FUNCTION: 0x00798410
SlotItemLocation::SlotItemLocation(const SlotItemLocation &source)
    : ItemLocation(source), slots(source.slots), noSlot(source.noSlot)
{
}

// FUNCTION: 0x007F4DC0
bool SlotItemLocation::SameKey(const ItemLocationKey &current, const ItemLocationKey &requested) const
{
    return current.slot == requested.slot;
}

// FUNCTION: 0x007F4DE0
void *SlotItemLocation::CreateIterator()
{
    return new SlotItemIteratorImpl(&slots);
}

// FUNCTION: 0x007F4EA0
CCItem *SlotItemLocation::ItemIn(int slot)
{
    return GetItemAt(ItemLocationKey(0, 0, ItemLocationKeySlotSet(slot, -1)));
}

// FUNCTION: 0x007F4EE0
int SlotItemLocation::GetSlotOfItem(CCItem *item)
{
    return FindItemLocationOrInvalid(item).slot;
}

// FUNCTION: 0x007F4F00
ItemLocationKey SlotItemLocation::FindLocationFor(CCItem *)
{
    ItemLocationKey key((UninitializedItemLocationKey()));
    // The staged writes reproduce VC8's stores for the invalid key.
    unsigned int *const headFields[] = {&key.index, &key.group, &key.slot};
    int *const tailFields[] = {&key.set, &key.reserved10, &key.reserved14};
    for (int i = 0; i < 3; ++i)
        *headFields[i] = 0xff;
    for (int i = 0; i < 3; ++i)
        *tailFields[i] = 0xff;
    for (int i = 0; i < 2; ++i)
        *headFields[i] = -1;
    key.index = 0;
    key.group = 0;
    key.slot = 0xff;
    key.set = -1;
    key.reserved10 = -1;
    key.reserved14 = -1;
    return key;
}

// FUNCTION: 0x007F4F30
CCItem *SlotItemLocation::GetItemByIndex(unsigned int index)
{
    return ItemIn(index);
}

// FUNCTION: 0x007F4F40
unsigned int SlotItemLocation::GetItemIdAt(int slot)
{
    CCItem *item = ItemIn(slot);
    if (item != 0)
    {
        return item->CGameObject_data.Get();
    }
    return 0xffffffff;
}

// FUNCTION: 0x007F4FD0
unsigned char SlotItemLocation::ContainsItem(void *item)
{
    SlotMap::Iterator current((SlotMap::Iterator::UninitTag()));
    SlotEntries::const_iterator &it = current.it;
    const SlotEntries *entries = &slots.entries;
    if (!entries->empty())
    {
        it = entries->begin();
        current.valid = true;
        while (current.valid)
        {
            CCItem *const &value = current.valid ? it->second : slots.defaultValue;
            if (value == item)
            {
                return true;
            }
            if (!current.valid)
            {
                break;
            }
            ++it;
            if (it == entries->end())
            {
                return false;
            }
        }
    }
    return false;
}

// FUNCTION: 0x007F5080
ItemLocationKey *SlotItemLocation::FindItemLocation(ItemLocationKey *out, CCItem *item)
{
    SlotItemLocation *owner = this;
    SlotSearch current;
    unsigned int slot;
    SlotEntries *entries = &slots.entries;
    if (!entries->empty())
    {
        current.it = entries->begin();
        current.valid = true;
        while (current.valid)
        {
            CCItem *const &value = CurrentItem(current, owner);
            if (value == item)
            {
                const unsigned int &key = CurrentSlot(current, owner);
                slot = key;
                out->set = -1;
                out->slot = slot;
                out->group = 0;
                out->index = 0;
                goto found;
            }
            if (!current.valid)
            {
                break;
            }
            ++current.it;
            if (current.it == entries->end())
            {
                break;
            }
        }
    }
    slot = owner->noSlot;
    out->set = -1;
    out->slot = slot;
    out->group = 0;
    out->index = 0;
found:
    // Keep the final two stores in the same order as the executable.
    static_cast<volatile ItemLocationKey *>(out)->reserved14 = -1;
    static_cast<volatile ItemLocationKey *>(out)->reserved10 = -1;
    return out;
}

#pragma intrinsic(_ReadBarrier)

// FUNCTION: 0x007F5170
CCItem *SlotItemLocation::GetItemAtLocation(const ItemLocationKey &location)
{
    const unsigned int &slot = location.slot;
    SlotMap *map = &slots;
    unsigned int count = map->entries.size();
    // Read the map size before reading the requested slot.
    _ReadBarrier();
    if (slot < count)
    {
        CCItem **item = &map->FindValue(slot);
        return *item;
    }
    return 0;
}

// FUNCTION: 0x007F51A0
void SlotItemLocation::AddSlot(unsigned int slot)
{
    SlotEntries &entries = slots.entries;
    SlotEntries::iterator end = entries.end();
    if (entries.find(slot) == end)
    {
        entries.insert(SlotEntries::value_type(slot, 0));
    }
}

// FUNCTION: 0x007F5200
void SlotItemLocation::AddAt(CCItem *item, const ItemLocationKey &location)
{
    SlotEntries &entries = slots.entries;
    SlotEntries::iterator end = entries.end();
    const unsigned int &slot = location.slot;
    if (entries.find(slot) != end)
    {
        entries[slot] = item;
    }
}

// FUNCTION: 0x007F5250
void SlotItemLocation::RemoveItem(CCItem *item)
{
    unsigned int slot = FindItemLocationOrInvalid(item).slot;
    if (slot != noSlot)
    {
        slots.entries[slot] = 0;
    }
}

// FUNCTION: 0x007F5290
SlotItemLocation::SlotItemLocation(void *owner, unsigned int invalidSlot) : ItemLocation((unsigned int)owner)
{
    noSlot = invalidSlot;
}

// FUNCTION: 0x007F5320
SlotItemLocation::~SlotItemLocation()
{
    slots.entries.clear();
}

bool SlotItemLocation::CanRemove(CCItem *)
{
    return true;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool SlotItemLocation::vf1C()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue_8 (0x00821560)
bool SlotItemLocation::CanAdd(CCItem *, ItemLocationKey const &)
{
    return 1;
}

// the exe folds this trivial body with Stub::GetDword_0x10 (0x0041F050)
int SlotItemLocation::GetItemCount()
{
    return static_cast<int>(slots.entries.size());
}
