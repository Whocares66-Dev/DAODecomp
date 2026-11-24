#include "../../include/ItemPossessor.h"
#include "../../include/CCItem.h"

extern unsigned int g_inventoryFlags;

class CCObject {
public:
    int IsEventEnabled(unsigned int key);

};

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, unsigned int a3, unsigned int a4, int a5, void* a6);
    void DeliverNow(unsigned int a, unsigned int b, int c, void* d);

};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
    int GetObjectById(unsigned int id);
    ItemPossessor* GetItemPossessorById(unsigned int id);

};

extern CClientExoApp* g_clientExoApp;

#include "Stub.h"

namespace SmartData {
class Attribute {
public:
    void* Get();

};
}

class CDataArrays {
public:
    char pad0[0x20];
    void SetObject(int idx, void* obj);
    void SetInteger(int idx, int value);
void SetFlag(int idx, int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned int creator;
    char pad1[0x28];
};


// From src/Game/0x00763020_ItemPossessor_ItemPossessor.cpp
// FUNCTION: 0x00763020
ItemPossessor::ItemPossessor()
{
}

// From src/Game/0x00763030_ItemPossessor_ItemPossessor.cpp
// FUNCTION: 0x00763030
ItemPossessor::~ItemPossessor() {}

// From src/Game/0x00763070_ItemPossessor_TakeItemsByTag.cpp
// FUNCTION: 0x00763070
ItemMove ItemPossessor::TakeItemsByTag(void* tag, int count)
{
    if (GetItemLocation() != 0) {
        ItemLocation* loc = GetItemLocation();
        return loc->RemoveByTag(*static_cast<const ECBase::ECString*>(tag), count);
    }
    return ItemMove();
}

// From src/Game/0x007630D0_ItemPossessor_CountItemsByTag.cpp
// FUNCTION: 0x007630D0
int ItemPossessor::CountItemsByTag(void* tag)
{
    if (GetItemLocation() != 0) {
        ItemLocation* loc = GetItemLocation();
        return loc->CountByTag(*static_cast<const ECBase::ECString*>(tag));
    }
    return 0;
}

// From src/Game/0x00763100_ItemPossessor_RaiseInventoryAddedEvent.cpp
// FUNCTION: 0x00763100
void ItemPossessor::RaiseInventoryAddedEvent(void* item)
{
    if (g_inventoryFlags & 2)
        return;
    unsigned int id = (unsigned int)unk14();
    CCObject* obj = (CCObject*)g_clientExoApp->GetObjectById(id);
    if (obj == 0)
        return;
    if (obj->IsEventEnabled(6) != 1)
        return;
    if (((Stub*)((char*)item + 0x5d0))->GetByte_0xC())
        return;
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 6;
    ev->creator = id;
    ev->SetObject(0, ((SmartData::Attribute*)((char*)item + 4))->Get());
    if ((g_inventoryFlags & 0x400) == 0) {
        ev->SetInteger(0, 0);
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, id, id, 10, ev);
        return;
    }
    ev->SetInteger(0, 1);
    g_clientExoApp->aiMaster->DeliverNow(id, id, 10, ev);
}

// From src/Game/0x00763240_ItemPossessor_RaiseInventoryRemovedEvent.cpp
// FUNCTION: 0x00763240
void ItemPossessor::RaiseInventoryRemovedEvent(void* item)
{
    if (g_inventoryFlags & 2)
        return;
    unsigned int id = (unsigned int)unk14();
    CCObject* obj = (CCObject*)g_clientExoApp->GetObjectById(id);
    if (obj == 0)
        return;
    if (obj->IsEventEnabled(7) != 1)
        return;
    if (((Stub*)((char*)item + 0x5d0))->GetByte_0xC())
        return;
    CScriptEvent* ev = new CScriptEvent();
    ev->type = 7;
    ev->creator = id;
    ev->SetObject(0, ((SmartData::Attribute*)((char*)item + 4))->Get());
    ev->SetFlag(0, (g_inventoryFlags >> 5) & 1);
    if ((g_inventoryFlags & 0x400) == 0) {
        ev->SetInteger(0, 0);
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, id, id, 10, ev);
        return;
    }
    ev->SetInteger(0, 1);
    g_clientExoApp->aiMaster->DeliverNow(id, id, 10, ev);
}

// From src/Game/0x00763390_ItemPossessor_OnItemAdded.cpp
// FUNCTION: 0x00763390
void ItemPossessor::OnItemAdded(void*item)
{
    int value = unk14();
    Stub* s = (Stub*)((char*)item + 0x440);
    s->SetDword_0x8(value);
    RaiseInventoryAddedEvent(item);
}

// From src/Game/0x007633C0_ItemPossessor_OnItemRemoved.cpp
// FUNCTION: 0x007633C0
void ItemPossessor::OnItemRemoved(void*item)
{
    Stub* s = (Stub*)((char*)item + 0x440);
    s->SetDword_0x8(-1);
    RaiseInventoryRemovedEvent(item);
}

// From src/Game/0x007633F0_ItemPossessor_MoveItemIn.cpp
// FUNCTION: 0x007633F0
ItemMove ItemPossessor::MoveItemIn(void* item)
{
    ItemMove r;
    ItemLocation* loc = GetItemLocation();
    if (loc != 0) {
        r = ItemLocation::MoveItemFindingPlace(item, loc);
    }
    return r;
}

// From src/Game/0x007634B0_ItemPossessor_MoveItemListIn.cpp
// FUNCTION: 0x007634B0
ItemMove ItemPossessor::MoveItemListIn(void* items)
{
    ItemMove r;
    ItemLocation* loc = GetItemLocation();
    if (loc != 0) {
        r = ItemLocation::MoveItemList(*static_cast<ECBase::ECDynArray<CCItem*>*>(items), loc);
    }
    return r;
}

// From src/Game/0x00763570_ItemPossessor_MoveAllItemsIn.cpp
// FUNCTION: 0x00763570
ItemMove ItemPossessor::MoveAllItemsIn(unsigned int sourceId)
{
    ItemPossessor * src = g_clientExoApp->GetItemPossessorById(sourceId);
    ItemLocation * srcLoc;
    if (src != 0) {
        srcLoc = src->GetItemLocation();
    } else {
        srcLoc = 0;
    }
    ItemLocation * dstLoc = GetItemLocation();
    ItemMove result;
    if (srcLoc != 0 && dstLoc != 0) {
        result = ItemLocation::MoveAllItems(srcLoc, dstLoc);
    }
    return result;
}

