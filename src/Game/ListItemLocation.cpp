// The original translation unit of the object 0x007CA4F0..0x007CACE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "ListItemLocation.h"
#include <vector>
#include "ListItemIteratorImpl.h" // verified class header (tools/adopt.py)
#include "ItemMove.h"
#include "CCItem.h"
#include "SmartData/Attribute.h"
#include "Gff4/BlockRef.h"
#include "ECBase/ECDynArray.h"
#include "ItemLocation.h"
#include "Gff4/Template.h"

extern unsigned int g_inventoryFlags;

class FlagGuard
{
  public:
    unsigned int saved;
    FlagGuard() : saved(g_inventoryFlags)
    {
        g_inventoryFlags = g_inventoryFlags | 0x46;
    }
    ~FlagGuard()
    {
        g_inventoryFlags = saved;
    }
};

template <> __declspec(noalias) void ECBase::ECDynArray<CCItem *>::RemoveValue(CCItem *const &);

#include "ItemLocationKey.h"

// FUNCTION: 0x007CA4F0
void ListItemLocation::SetMaxInventorySize(int maxSize)
{
    maxItems.Set(maxSize);
}

// From src/Game/0x007CA500_ListItemLocation_CreateIterator.cpp
// FUNCTION: 0x007CA500
void *ListItemLocation::CreateIterator()
{
    return new ListItemIteratorImpl(&items);
}

// From src/Game/0x007CA590_ListItemIteratorImpl_CurrentLocation.cpp
// FUNCTION: 0x007CA590
ItemLocationKey ListItemIteratorImpl::CurrentLocation()
{
    return ItemLocationKey(ItemLocationKeyHead(index, 0));
}

// FUNCTION: 0x007CA5C0
bool ListItemLocation::SameKey(const ItemLocationKey &a, const ItemLocationKey &b) const
{
    return a.index == b.index;
}

// FUNCTION: 0x007CA5E0
ItemLocationKey ListItemLocation::FindLocationFor(CCItem *item)
{
    int index = 0;
    CCItem *other;
    unsigned int group;
    if (ItemLocation::GetItemCount() > 0)
    {
        do
        {
            other = (CCItem *)GetItemByIndex(index);
            if (item->IsStackable())
            {
                if (static_cast<unsigned char>(item->CanStack(other)))
                {
                    return FindItemLocationOrInvalid(other);
                }
            }
            else if (item->CanMergeWith(other))
            {
                ItemLocationKey k = FindItemLocationOrInvalid(other);
                return ItemLocationKey(ItemLocationKeyHead(index, k.group), 0xff);
            }
            index++;
        } while (index < ItemLocation::GetItemCount());
        group = other != 0 ? FindItemLocationOrInvalid(other).group + 1 : 1;
    }
    else
    {
        group = 1;
    }
    return ItemLocationKey(ItemLocationKeyHead(ItemLocation::GetItemCount(), group), 0xff);
}

// FUNCTION: 0x007CA6C0
ItemLocationKey ListItemLocation::PositionToLocation(void *position)
{
    const Vector3 &point = *static_cast<const Vector3 *>(position);
    unsigned int x = static_cast<unsigned int>(point.x);
    unsigned int y = static_cast<unsigned int>(point.y);
    return ItemLocationKey(ItemLocationKeyHead(x, y));
}

// FUNCTION: 0x007CA730
void *ListItemLocation::LocationToPosition(void *outPosition, void *location)
{
    unsigned int *loc = (unsigned int *)location;
    float *__restrict out = (float *)outPosition;
    out[0] = (float)loc[0];
    location = (void *)loc[1];
    out[1] = (float)(unsigned int)location;
    out[2] = 0.0f;
    return outPosition;
}

// From src/Game/0x007CA770_ListItemLocation_ReAddItem.cpp
// FUNCTION: 0x007CA770
void ListItemLocation::ReAddItem(void *item)
{
    FlagGuard guard;
    Remove((CCItem *)item, -1);
    AddItemFindingPlace((CCItem *)item);
}

// From src/Game/0x007CA810_ListItemLocation_SaveItemList.cpp
// FUNCTION: 0x007CA810
void ListItemLocation::SaveItemList(void *blockRef, unsigned int arg)
{
    if (*(int *)blockRef != 0)
    {
        ItemLocation::SaveItemList(blockRef, arg);
        int value = maxItems.Get();
        ((Gff4::BlockRef *)blockRef)->SetInt32(0x3f62, &value);
    }
}

// FUNCTION: 0x007CA850
CCItem *ListItemLocation::GetItemByIndex(unsigned int index)
{
    return items[index];
}

// FUNCTION: 0x007CA890
bool ListItemLocation::CanAdd(CCItem *item, const ItemLocationKey &location)
{
    if (g_inventoryFlags & 0x10)
        return true;
    int count = items.InlineSize();
    SmartData::Attribute<int> *attr = &maxItems;
    bool full;
    if (count >= attr->Get() && attr->Get() != -1)
        full = true;
    else
        full = false;
    if (item->IsStackable())
    {
        CCItem *other = GetItemAt(location);
        if (other != 0 && (unsigned char)item->CanStack(other))
            return true;
    }
    return !full;
}

// FUNCTION: 0x007CA920
int ListItemLocation::GetItemCount()
{
    return items.InlineSize();
}

// FUNCTION: 0x007CA940
CCItem *ListItemLocation::GetItemAtLocation(const ItemLocationKey &location)
{
    unsigned int idx = location.index;
    if (idx < items.InlineSize())
        return items[idx];
    return 0;
}

// FUNCTION: 0x007CA990
void ListItemLocation::LoadItemList(void *blockRef, unsigned int arg)
{
    if (*(int *)blockRef != 0)
    {
        SmartData::Attribute<int> *a = &maxItems;
        unsigned int value = a->Get();
        a->Set(((Gff4::BlockRef *)blockRef)->GetRawDword(0x3f62, &value));
        ItemLocation::LoadItemList(blockRef, arg);
    }
}

// FUNCTION: 0x007CA9E0
unsigned char ListItemLocation::ContainsItem(void *item)
{
    CCItem *id = (CCItem *)item;
    return items.VectorContains(id);
}

// FUNCTION: 0x007CAA00
ItemLocationKey *ListItemLocation::FindItemLocation(ItemLocationKey *out, CCItem *item)
{
    if ((unsigned char)ContainsItemOrFalse(item))
    {
        // the exe searches a copy of the item word (stored to the argument slot before the call)
        int idx = items.IndexOf(reinterpret_cast<CCItem *>(reinterpret_cast<unsigned int>(item))); // HACK(0x007CAA00)
        int group = item->stackingGroupId.Get();
        volatile ItemLocationKey *key = out;
        key->group = group;
        key->index = idx;
        key->slot = 0xff;
        key->set = -1;
        key->field10 = -1;
        key->field14 = -1;
        return out;
    }
    *out = ItemLocation::s_invalidLocation;
    return out;
}

// FUNCTION: 0x007CAAA0
void ListItemLocation::RemoveItem(CCItem *item)
{
    items.RemoveValue(item);
    itemCount.Set(items.InlineSize());
}

// FUNCTION: 0x007CAAE0
ListItemLocation::ListItemLocation(unsigned int owner)
    : ItemLocation(owner), items(0), itemCount(0), maxItems(0x60), sortMode(0)
{
}

// From src/Data/0x007CAB80_ListItemLocation_GetSortMode.cpp
// FUNCTION: 0x007CAB80
int ListItemLocation::GetSortMode()
{
    return sortMode.Get();
}

// From src/Game/0x007CAB90_ListItemLocation_ListItemLocation.cpp
// FUNCTION: 0x007CAB90
ListItemLocation::~ListItemLocation()
{
    items.DeleteAllVirtual(0);
}

// FUNCTION: 0x007CAC30
void ListItemLocation::AddAt(CCItem *item, const ItemLocationKey &location)
{
    unsigned int index = location.index;
    ECBase::ECDynArray<CCItem *> *arr = &items;
    arr->InsertAt(item, index);
    int count = arr->InlineSize();
    itemCount.Set(count);
    item->stackingGroupId.Set(location.group);
}

// FUNCTION: 0x007CAC90
void __cdecl ListItemLocation::AddSaveFieldsToSchema(void *tmpl, unsigned int listLabel, unsigned int unused)
{
    ItemLocation::AddItemListToSchema((Gff4::Template *)tmpl, (Gff4::RootedFile *)listLabel, unused);
    ((Gff4::Template *)tmpl)->AddField(0x3f62, Gff4::FieldType(5));
}

// FUNCTION: 0x00722AE0
bool ListItemLocation::CanRemove(CCItem *)
{
    return true;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool ListItemLocation::vf1C()
{
    return 0;
}
