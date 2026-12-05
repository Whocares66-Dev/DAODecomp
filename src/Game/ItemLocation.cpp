// The original translation unit of the object 0x00761170..0x00763020 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include <windows.h>
#include "Math/Vector3f.h"
#include "ItemIteratorHandle.h" // first: its iterator interface still names the key type ItemLocation
#include "ItemLocation.h"
#include "ItemMove.h"
#include "CCItem.h"
#include "CResGFF.h"
#include "CClientExoApp.h"
#include "ItemPossessor.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "Math/Vector3.h"
#include "SaveLoadProxy.h"
#include "CResRef.h"
#include "ECBase/ECDynArrayOps.h"

template <class T> void ECBase::ECDynArray<T>::append(const ECDynArray *other)
{
    this->reserve(this->size() + other->size());
    this->insert(this->end(), other->begin(), other->end());
}

extern unsigned int g_inventoryFlags;

extern CClientExoApp *g_clientExoApp;

template __declspec(noinline) bool std::vector<CCItem *>::empty() const;

template __declspec(noinline) void std::vector<void *>::push_back(void *const &value);

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() const throw()
{
    return this->value;
}

static __forceinline bool IterValid(const ItemIteratorHandle &it)
{
    return it.handle && static_cast<unsigned char>(static_cast<ItemIteratorImpl *>(it)->IsValid());
}

static __forceinline CCItem *IterCurrent(const ItemIteratorHandle &it)
{
    return it.handle ? static_cast<ItemIteratorImpl *>(it)->Current() : 0;
}

static __forceinline int IterCurrentId(const ItemIteratorHandle &it)
{
    return it.handle ? static_cast<ItemIteratorImpl *>(it)->CurrentId() : -1;
}

static __forceinline void IterNext(const ItemIteratorHandle &it)
{
    if (it.handle)
        static_cast<ItemIteratorImpl *>(it)->Next();
}

// Sets bits of g_inventoryFlags for the scope.
struct InventoryFlagGuard
{
    unsigned int saved;
    InventoryFlagGuard(unsigned int bits) : saved(g_inventoryFlags)
    {
        g_inventoryFlags = g_inventoryFlags | bits;
    }
    ~InventoryFlagGuard()
    {
        g_inventoryFlags = saved;
    }
};

static __forceinline void AddListField(Gff4::Template *schema, Gff4::RootedFile *file, Gff4::Template *t,
                                       unsigned int id)
{
    schema->AddField(id, Gff4::FieldType(file->AddTemplate(t) | 0xc0000000));
}

// FUNCTION: 0x00761170
ItemLocation::ItemLocation(unsigned int ownerId) : ownerId(ownerId)
{
}

// FUNCTION: 0x00761190
ItemLocation::~ItemLocation()
{
}

// FUNCTION: 0x007611A0
bool ItemLocation::CanAddChecked(CCItem *item, const ItemLocationKey &location)
{
    if (g_inventoryFlags & 0x100)
    {
        return true;
    }
    return item && CanAdd(item, location);
}

// FUNCTION: 0x007611E0
bool ItemLocation::CanRemoveChecked(CCItem *item)
{
    if (g_inventoryFlags & 0x100)
    {
        return true;
    }
    return item && CanRemove(item);
}

// FUNCTION: 0x00761220
int ItemLocation::GetItemCount()
{
    return GetItemCount();
}

// FUNCTION: 0x00761230
int ItemLocation::ContainsItemOrFalse(void *item)
{
    if (item != 0)
    {
        if (ContainsItem(item))
        {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00761260
CCItem *ItemLocation::GetItemAt(const ItemLocationKey &location)
{
    return GetItemAtLocation(location);
}

// FUNCTION: 0x00761270
int ItemLocation::CountItems()
{
    return ItemLocation::GetItemCount();
}

// FUNCTION: 0x00761280
void *ItemLocation::GetItemAttributeByIndex(int index)
{
    return static_cast<SmartData::IAttribute *>(GetItemByIndex(index));
}

// FUNCTION: 0x007612A0
bool ItemLocation::CanAdd(CCItem *item, const ItemLocationKey &location)
{
    return item != 0;
}

// FUNCTION: 0x007612B0
bool ItemLocation::CanRemove(CCItem *item)
{
    return item != 0;
}

// FUNCTION: 0x007612E0
inline __declspec(noinline) ItemLocationKey ItemLocation::FindItemLocationOrInvalid(CCItem *item)
{
    struct
    {
        unsigned int tag;
        unsigned int key[sizeof(ItemLocationKey) / sizeof(unsigned int)]; // filled by the lookup, not constructed
    } buf;
    ItemLocationKey *src;
    buf.tag = 0;
    if (item != 0)
    {
        src = FindItemLocation(reinterpret_cast<ItemLocationKey *>(buf.key), item);
    }
    else
    {
        src = &s_invalidLocation;
    }
    return *src;
}

// FUNCTION: 0x00761340
ItemLocationKey ItemLocation::FindLocationForOrInvalid(CCItem *item)
{
    return item != 0 ? FindLocationFor(item) : s_invalidLocation;
}

// FUNCTION: 0x007613A0
CCItem *ItemLocation::FindByTag(const ECBase::ECString &tag)
{
    ItemIteratorHandle handle(this);
    while (IterValid(handle))
    {
        CCItem *item = IterCurrent(handle);
        if (item && item->tagText == tag)
            return item;
        IterNext(handle);
    }
    return 0;
}

// FUNCTION: 0x00761470
void ItemLocation::SaveEmptyItemList(void *saveStruct, unsigned int fieldId)
{
    Gff4::BlockRef *ref = (Gff4::BlockRef *)saveStruct;
    if (ref->block != 0)
    {
        Gff4::BlockRef list;
        ref->GetStructListField(&list, fieldId);
        if (list.block != 0)
        {
            list.ResizeList(0);
        }
    }
}

// FUNCTION: 0x007614B0
void ItemLocation::MakeAllItemsDroppable(int unused)
{
    ItemIteratorHandle it(this);
    for (; IterValid(it); IterNext(it))
    {
        if (IterCurrent(it))
            IterCurrent(it)->droppable = true;
    }
}

// FUNCTION: 0x00761560
ItemLocationKey ItemLocation::PositionToLocation(void *positionIn)
{
    return s_invalidLocation;
}

// FUNCTION: 0x007615A0
void *ItemLocation::LocationToPosition(void *outVector, void *locationIn)
{
    const Vector3f &zero = Vector3f::Zero();
    Vector3 *__restrict out = static_cast<Vector3 *>(outVector);
    out->x = zero.x;
    out->y = zero.y;
    out->z = zero.z;
    return outVector;
}

// FUNCTION: 0x007615F0
int ItemLocation::CountByTag(const ECBase::ECString &tag)
{
    int count = 0;
    ItemIteratorHandle it(this);
    while (IterValid(it))
    {
        CCItem *item = IterCurrent(it);
        if (item && item->tagText == tag)
        {
            if (item->IsStackable())
                count += item->stackSize.Get();
            else
                count++;
        }
        IterNext(it);
    }
    return count;
}

// From src/Game/0x007616C0_ItemMove_ItemMove.cpp
// FUNCTION: 0x007616C0
ItemMove::~ItemMove()
{
}

// FUNCTION: 0x00761720
void ItemLocation::DestroyAllItems()
{
    ItemIteratorHandle it(this);
    for (; IterValid(it); IterNext(it))
    {
        CCItem *item = IterCurrent(it);
        if (item != 0)
        {
            if (Remove(item, -1).success)
                delete item;
        }
    }
}

// From src/Game/0x007617F0_ItemMove_ItemMove.cpp
// FUNCTION: 0x007617F0
ItemMove::ItemMove() : success(0), item(0), displaced(0), itemChanged(0), count(0)
{
}

// FUNCTION: 0x00761870
void ItemLocation::AppendItemsTo(void *outVector)
{
    unsigned int n = ItemLocation::GetItemCount();
    ECBase::ECDynArray<void *> *out = (ECBase::ECDynArray<void *> *)outVector;
    out->ReserveIfAboveSize(n);
    {
        ItemIteratorHandle it(this);
        while (IterValid(it))
        {
            if (IterCurrent(it))
            {
                void *item = IterCurrent(it);
                out->push_back(item);
            }
            IterNext(it);
        }
    }
}

// FUNCTION: 0x00761940
ItemMove ItemLocation::AddItemFindingPlace(CCItem *item)
{
    if (item != 0)
    {
        InventoryFlagGuard guard(8);
        return Add(item, FindLocationForOrInvalid(item));
    }
    return ItemMove();
}

// FUNCTION: 0x007619E0
ItemMove ItemLocation::Remove(CCItem *item, int requestedCount)
{
    ItemMove result;
    ItemMove *out = &result;
    if (item != 0)
    {
        out->key = FindItemLocationOrInvalid(item);
        volatile int limitStorage = item->stackSize.Get();
        int &limit = const_cast<int &>(limitStorage);
        if (item->infiniteStock.Get())
        {
            limitStorage = 0x7fffffff;
        }
        int count = requestedCount;
        if (count == -1 || count > limit)
        {
            count = limit;
        }
        if (count <= 0 || count >= limit)
        {
            RemoveItem(item);
            out->item = item;
        }
        else
        {
            out->item = item->SplitOff(count);
            out->itemChanged = 1;
        }
        if (out->item != 0)
        {
            out->item->location = 0;
            OnItemRemoved(out);
            ItemPossessor *p = g_clientExoApp->GetItemPossessorById(ownerId);
            if (p != 0)
            {
                p->OnItemRemoved(out->item);
            }
            out->count = count;
            out->success = 1;
        }
    }
    return result;
}

// FUNCTION: 0x00761B30
ItemMove ItemLocation::RemoveByTag(const ECBase::ECString &tag, int count)
{
    bool noLimit = count == -1;
    int remaining = noLimit ? 0x7fffffff : count;
    ItemMove out;
    out.count = 0;
    {
        ItemIteratorHandle iter(this);
        while (IterValid(iter))
        {
            if (!noLimit && out.count >= count)
                break;
            if (IterCurrent(iter) != 0)
            {
                CCItem *a = IterCurrent(iter);
                if (a->tagText == tag)
                {
                    if (iter.handle)
                        static_cast<ItemIteratorImpl *>(iter)->Current();
                    CCItem *item = IterCurrent(iter);
                    ItemMove m = Remove(item, remaining);
                    if (m.success)
                    {
                        out.displaced.push_back(m.item);
                        out.count += m.count;
                        remaining -= m.count;
                    }
                }
            }
            IterNext(iter);
        }
    }
    *(bool *)&out.success = noLimit || remaining == 0;
    return out;
}

// FUNCTION: 0x00761D10
void ItemLocation::SaveItemList(void *structBuilder, unsigned int listId)
{
    __declspec(align(16)) struct
    {
        int v[4];
    } pos;
    Gff4::BlockRef *sb = (Gff4::BlockRef *)structBuilder;
    if (sb->block != 0)
    {
        Gff4::BlockRef list;
        sb->GetStructListField(&list, listId);
        if (list.block != 0)
        {
            ECBase::ECDynArray<CCItem *> items(0);
            {
                ItemIteratorHandle it(this);
                while (IterValid(it))
                {
                    if (it.handle == 0)
                        break;
                    CCItem *item = static_cast<ItemIteratorImpl *>(it)->Current();
                    if (item != 0)
                    {
                        if (!item->defaultAmmo.Get())
                        {
                            items.push_back(item);
                        }
                    }
                    if (it.handle == 0)
                        break;
                    static_cast<ItemIteratorImpl *>(it)->Next();
                }
            }
            list.ResizeList(items.InlineSize());
            for (unsigned int i = 0; i < items.InlineSize(); ++i)
            {
                Gff4::BlockRef elem;
                list.GetStructListElement(&elem, i);
                CCItem *const *savedItem = items.RawFirst() != 0 && i < items.InlineSize()
                                               ? items.RawFirst() + i
                                               : &ECBase::ECDynArray<CCItem *>::s_default;
                CCItem *item = *savedItem;
                item->SaveToStruct(&elem);
                ItemLocationKey key = FindItemLocationOrInvalid(item);
                LocationToPosition(&pos, &key);
                elem.SetVector3(4, &pos);
            }
        }
    }
}

// FUNCTION: 0x00761EC0
void ItemLocation::LoadItemsFromTemplate(void *gff_struct, int template_index)
{
    CResGFF *gff = (CResGFF *)gff_struct;
    char list[20];
    unsigned int elem;

    if (gff->GetList(list, (unsigned int *)template_index, "ItemList") == 1)
    {
        unsigned int index = 0;
        if (gff->GetListCount(list) > 0)
        {
            do
            {
                gff->GetListElement(&elem, list, index);
                CCItem *item = new CCItem(-1, 0);
                if (item != 0)
                {
                    if (!item->LoadFromListEntry(gff, &elem))
                    {
                        delete item;
                    }
                    else
                    {
                        AddItemFindingPlace(item);
                    }
                }
                index = index + 1;
            } while (index < gff->GetListCount(list));
        }
    }
}

// FUNCTION: 0x00762010
ItemMove __cdecl ItemLocation::TryAddItem(CCItem *item, ItemLocation *dest, const ItemLocationKey &location)
{
    ItemMove result;
    result.item = item;
    if (item != 0 && dest != 0 && dest->CanAddChecked(item, location))
    {
        result = dest->Add(item, location);
        if (!result.success)
            result.displaced.push_back(result.item);
    }
    return result;
}

// FUNCTION: 0x00762100
ItemMove ItemLocation::RemoveItemFromItsLocation(CCItem *item, int count)
{
    ItemMove result;
    result.item = item;
    if (item != 0)
    {
        ItemLocation *loc = item->location;
        if (loc != 0)
        {
            if (loc->CanRemoveChecked(item))
            {
                result = loc->Remove(item, count);
            }
        }
        else
        {
            result.success = 1;
            result.item = item;
        }
    }
    return result;
}

// From src/Game/0x007621E0_ItemMove_DestroyDisplacedItems.cpp
// FUNCTION: 0x007621E0
void ItemMove::DestroyDisplacedItems()
{
    for (unsigned int i = 0; i < displaced.size(); ++i)
    {
        displaced[i]->ForScript_DestroyObject(0);
    }
    displaced.Clear(false);
}

// FUNCTION: 0x00762240
ItemMove ItemLocation::Add(CCItem *item, const ItemLocationKey &location)
{
    ItemMove result;
    if (item)
    {
        result.key = location;
        result.item = item;
        bool skipStacking = (g_inventoryFlags & 1) != 0;

        CCItem *existing = GetItemAt(location);
        if (!skipStacking && (!existing || (unsigned char)item->CanStack(existing)))
        {
            if (existing)
            {
                if (existing->MergeStack(item))
                {
                    item->ForScript_DestroyObject(0);
                    result.item = existing;
                    result.itemChanged = true;
                    result.success = true;
                }
                else
                {
                    ItemLocationKey alternative = FindLocationForOrInvalid(result.item);
                    if (!SameKey(alternative, location))
                        return TryAddItem(result.item, this, alternative);
                    if (vf1C())
                    {
                        result.item = existing;
                        result.success = true;
                        result.itemChanged = true;
                        result.displaced.push_back(item);
                    }
                }
            }

            if (!result.success)
            {
                ItemIteratorHandle it(this);
                while (IterValid(it))
                {
                    CCItem *current = it.handle ? static_cast<ItemIteratorImpl *>(it)->Current() : 0;
                    if (current)
                    {
                        int id = IterCurrentId(it);
                        if (id != item->CGameObject_data.Get() && (unsigned char)item->CanStack(current) &&
                            current->MergeStack(item))
                        {
                            item->ForScript_DestroyObject(0);
                            result.item = current;
                            result.success = true;
                            result.itemChanged = true;
                            break;
                        }
                    }
                    IterNext(it);
                }
            }
        }

        if (!result.success)
        {
            if (vf1C())
            {
                CCItem *occupant = GetItemAt(location);
                if (occupant)
                {
                    if (CanRemoveChecked(occupant))
                    {
                        Remove(occupant, -1);
                        result.displaced.push_back(occupant);
                    }
                    else
                    {
                        result.success = false;
                        return result;
                    }
                }
            }
            AddAt(item, location);
            result.item = item;
            result.success = true;
        }

        result.item->location = this;
        OnItemAdded(&result);
        ItemPossessor *possessor = g_clientExoApp->GetItemPossessorById(ownerId);
        if (possessor)
            possessor->OnItemAdded(result.item);
    }
    return result;
}

// FUNCTION: 0x00762610
void ItemLocation::AddItemListToSchema(Gff4::Template *schema, Gff4::RootedFile *file, unsigned int id)
{
    Gff4::Template t(0x314c5449);
    CCItem::SaveSchema(&t, file);
    AddListField(schema, file, &t, id);
}

// From src/Game/0x007626C0_ItemLocation_LoadItemList.cpp
template __declspec(noinline) bool std::vector<void *>::empty() const; // the exe calls it out of line (0x0086BEE0)

static __forceinline int LoadTemplateName(CCItem *item, const ECBase::ECString &name)
{
    CResRef ref(name);
    return item->LoadTemplate(&ref, true, 0);
}

// The string field's default is the address of a zero temporary (the exe
// shares its slot with the dword field's -1).
// FUNCTION: 0x007626C0
void ItemLocation::LoadItemList(void *structReader, unsigned int listId)
{
    if (*(int *)structReader != 0)
    {
        Gff4::BlockRef list;
        ((Gff4::BlockRef *)structReader)->GetStructListField(&list, listId);
        if (list.block != 0)
        {
            DestroyAllItems();
            InventoryFlagGuard guard(0x40);
            unsigned int count = list.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef entry;
                list.GetStructListElement(&entry, i);
                if (entry.block != 0)
                {
                    unsigned int defItemId = (unsigned int)-1;
                    unsigned int itemId = entry.GetRawDword(0x17, &defItemId);
                    CCItem *item = g_clientExoApp->GetItemById(itemId);
                    if (item == 0)
                    {
                        ECBase::ECString name =
                            entry.GetStringById(3, reinterpret_cast<const ECBase::ECString &>((const int &)0));
                        if (name.size() > 0)
                        {
                            item = new CCItem(itemId, 0);
                            if (item == 0)
                            {
                                return;
                            }
                            if (LoadTemplateName(item, name) != 0)
                            {
                                item->wsD = name;
                            }
                            else
                            {
                                delete item;
                                item = 0;
                                if (g_clientExoApp->GetGameMode() == 0xb)
                                {
                                    g_clientExoApp->saveLoadProxy->SetFlag_0x170(true);
                                }
                            }
                        }
                    }
                    if (item != 0)
                    {
                        item->LoadFromStruct(&entry);
                        __declspec(align(16)) struct
                        {
                            float x, y, z, w;
                        } p;
                        p.x = item->position.x;
                        p.y = item->position.y;
                        p.z = item->position.z;
                        ItemLocationKey key = PositionToLocation(&p);
                        ItemMove move = Add(item, key);
                        if (!move.displaced.empty())
                        {
                            move.DestroyDisplacedItems();
                        }
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00762990
ItemMove ItemLocation::MoveItemTo(CCItem *item, ItemLocation *location, const ItemLocationKey *requestedKey)
{
    ItemMove move;
    move.item = item;
    if (item && location)
    {
        if (item->location == location && location->SameKey(location->FindItemLocationOrInvalid(item), *requestedKey))
        {
            move.item = item;
            move.success = 1;
            return move;
        }
        bool canRemove = !item->location || item->location->CanRemoveChecked(item);
        const ItemLocationKey *key = static_cast<const ItemLocationKey *volatile &>(requestedKey);
        bool canAdd = location->CanAddChecked(item, *key);
        if (canRemove && canAdd)
        {
            ItemMove removed = RemoveItemFromItsLocation(item, -1);
            if (removed.success)
                move = TryAddItem(removed.item, location, *key);
        }
    }
    return move;
}

// FUNCTION: 0x00762B90
ItemMove __cdecl ItemLocation::AddItemTo(CCItem *item, ItemLocation *dest)
{
    if (item != 0)
    {
        InventoryFlagGuard guard(8);
        return TryAddItem(item, dest, dest->FindLocationForOrInvalid(item));
    }
    return ItemMove();
}

// FUNCTION: 0x00762C40
ItemMove ItemLocation::MoveItemFindingPlace(void *item, ItemLocation *dest)
{
    if (item != 0)
    {
        InventoryFlagGuard guard(8);
        ItemMove moved = MoveItemTo((CCItem *)item, dest, &dest->FindLocationForOrInvalid((CCItem *)item));
        if (dest != 0)
        {
            unsigned int ownerId = dest->ownerId;
            ItemPossessor *p = g_clientExoApp->GetItemPossessorById(ownerId);
            if (p != 0)
            {
                p->SendInventoryFullTelemetry(reinterpret_cast<bool *>(&moved));
            }
        }
        return moved;
    }
    return ItemMove();
}

// FUNCTION: 0x00762D60
ItemMove ItemLocation::MoveItemList(ECBase::ECDynArray<CCItem *> &list, ItemLocation *dest)
{
    ItemMove result;
    result.success = 1;
    for (unsigned int i = 0; i < list.size(); ++i)
    {
        ItemMove local = ItemLocation::MoveItemFindingPlace(list[i], dest);
        if (!local.success)
        {
            result.success = 0;
        }
        if (!local.displaced.empty())
        {
            result.displaced.append(&local.displaced);
        }
    }
    return result;
}

// FUNCTION: 0x00762E90
ItemMove ItemLocation::MoveAllItems(ItemLocation *src, ItemLocation *dest)
{
    CCItem *item;
    if (src == 0 || dest == 0)
        return ItemMove();
    ECBase::ECDynArray<CCItem *> items(0);
    items.ReserveIfAboveSize(src->ItemLocation::GetItemCount());
    {
        ItemIteratorHandle it(src);
        for (; IterValid(it); IterNext(it))
        {
            item = IterCurrent(it);
            items.push_back(item);
        }
    }
    return MoveItemList(items, dest);
}

ItemLocationKey ItemLocation::s_invalidLocation;

// Folded trivial base virtuals (Stub::NoOp_4 0x00455850, Stub::ReturnZero 0x004137B0).
void ItemLocation::ReAddItem(void *)
{
}

int ItemLocation::GetSortMode()
{
    return 0;
}

void ItemLocation::OnItemAdded(void *)
{
}

void ItemLocation::OnItemRemoved(void *)
{
}

// folded in the exe with Stub::SetDword_0x4 (0x00837BF0)
__declspec(noinline) void ItemLocation::SetOwnerId(unsigned int id)
{
    ownerId = id;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// From src/Game/0x00762FB0_ItemMove_MoveItemsTo.cpp
// FUNCTION: 0x00762FB0
void ItemMove::MoveItemsTo(ItemLocation *holder)
{
    for (unsigned int i = 0; i < displaced.size(); ++i)
    {
        ItemLocation::MoveItemFindingPlace(displaced[i], holder);
    }
    displaced.Clear(false);
}
