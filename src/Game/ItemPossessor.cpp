#include "PCH/GamePCH.h"
#include "CScriptEvent.h"
#include "ItemPossessor.h"
#include "ItemMove.h"
#include "CCItem.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "Game/ScriptConstants.h"
#include <new>

extern unsigned int g_inventoryFlags;

// FUNCTION: 0x00763020
ItemPossessor::ItemPossessor()
{
}

// FUNCTION: 0x00763030
ItemPossessor::~ItemPossessor()
{
}

// FUNCTION: 0x00763040
ItemMove ItemPossessor::RemoveItemFromItsLocation(CCItem *item, int count)
{
    return ItemLocation::RemoveItemFromItsLocation(item, count);
}

// FUNCTION: 0x00763070
ItemMove ItemPossessor::TakeItemsByTag(ECBase::ECString *tag, int count)
{
    if (GetItemLocation() != 0)
    {
        ItemLocation *loc = GetItemLocation();
        return loc->RemoveByTag(*tag, count);
    }
    return ItemMove();
}

// FUNCTION: 0x007630D0
int ItemPossessor::CountItemsByTag(ECBase::ECString *tag)
{
    if (GetItemLocation() != 0)
    {
        ItemLocation *loc = GetItemLocation();
        return loc->CountByTag(*tag);
    }
    return 0;
}

// FUNCTION: 0x00763100
void ItemPossessor::RaiseInventoryAddedEvent(CCItem *item)
{
    if (g_inventoryFlags & 2)
        return;
    unsigned int id = GetOwnerId();
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj == 0)
        return;
    if (obj->IsEventEnabled(ScriptConst::EVENT_TYPE_INVENTORY_ADDED) != 1)
        return;
    if (item->defaultAmmo.Get())
        return;
    CScriptEvent *ev = new CScriptEvent();
    ev->type = ScriptConst::EVENT_TYPE_INVENTORY_ADDED;
    ev->creator = id;
    ev->SetObject(0, item->CGameObject_data.Get());
    if ((g_inventoryFlags & 0x400) == 0)
    {
        ev->SetInteger(0, 0);
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, id, id, 10, ev);
        return;
    }
    ev->SetInteger(0, 1);
    g_clientExoApp->aiMaster->DeliverNow(id, id, 10, ev);
}

// FUNCTION: 0x00763240
void ItemPossessor::RaiseInventoryRemovedEvent(CCItem *item)
{
    if (g_inventoryFlags & 2)
        return;
    unsigned int id = GetOwnerId();
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    if (obj == 0)
        return;
    if (obj->IsEventEnabled(ScriptConst::EVENT_TYPE_INVENTORY_REMOVED) != 1)
        return;
    if (item->defaultAmmo.Get())
        return;
    CScriptEvent *ev = new CScriptEvent();
    ev->type = ScriptConst::EVENT_TYPE_INVENTORY_REMOVED;
    ev->creator = id;
    ev->SetObject(0, item->CGameObject_data.Get());
    ev->SetFlag(0, (g_inventoryFlags >> 5) & 1);
    if ((g_inventoryFlags & 0x400) == 0)
    {
        ev->SetInteger(0, 0);
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, id, id, 10, ev);
        return;
    }
    ev->SetInteger(0, 1);
    g_clientExoApp->aiMaster->DeliverNow(id, id, 10, ev);
}

// FUNCTION: 0x00763390
void ItemPossessor::OnItemAdded(CCItem *item)
{
    int value = GetOwnerId();
    item->SetOwnerId(value);
    RaiseInventoryAddedEvent(item);
}

// FUNCTION: 0x007633C0
void ItemPossessor::OnItemRemoved(CCItem *item)
{
    item->SetOwnerId(-1);
    RaiseInventoryRemovedEvent(item);
}

// FUNCTION: 0x007633F0
ItemMove ItemPossessor::MoveItemIn(CCItem *item)
{
    ItemMove r;
    ItemLocation *loc = GetItemLocation();
    if (loc != 0)
    {
        r = ItemLocation::MoveItemFindingPlace(item, loc);
    }
    return r;
}

// FUNCTION: 0x007634B0
ItemMove ItemPossessor::MoveItemListIn(ECBase::ECDynArray<CCItem *> *items)
{
    ItemMove r;
    ItemLocation *loc = GetItemLocation();
    if (loc != 0)
    {
        r = ItemLocation::MoveItemList(*items, loc);
    }
    return r;
}

// FUNCTION: 0x00763570
ItemMove ItemPossessor::MoveAllItemsIn(unsigned int sourceId)
{
    ItemPossessor *src = g_clientExoApp->GetItemPossessorById(sourceId);
    ItemLocation *srcLoc;
    if (src != 0)
    {
        srcLoc = src->GetItemLocation();
    }
    else
    {
        srcLoc = 0;
    }
    ItemLocation *dstLoc = GetItemLocation();
    ItemMove result;
    if (srcLoc != 0 && dstLoc != 0)
    {
        result = ItemLocation::MoveAllItems(srcLoc, dstLoc);
    }
    return result;
}

// Slot 4 of ItemPossessor's table is the exe's shared empty "ret 4" body (0x00455850).
void ItemPossessor::SendInventoryFullTelemetry(const ItemMove *)
{
}
