// Candidate for 0x006A72E0 CCCreature::HandleMessage_DropItemMessage.

// Supply the missing static member alongside the shared ItemLocation declaration.
#define MoveItemFindingPlace RemoveItemFromItsLocation(CCItem* item, int count); static ItemMove MoveItemFindingPlace
#include "ItemMove.h"  // verified class header (tools/adopt.py)
#undef MoveItemFindingPlace

// The first CCItem vtable slot is its deleting destructor.
struct ItemDestructionView {
    virtual ~ItemDestructionView();
};

class CCCreatureStats {
public:
    void UpdateQuickbarUsable();
};

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
extern int g_inventoryFlags;

class CCCreature {
public:
    char pad0[0x7C4];
    SmartData::Attribute stats;   // 0x7C4
    bool HandleMessage_DropItemMessage(unsigned int* msg);
};

class InventoryFlagsScope {
public:
    int saved;
    InventoryFlagsScope(int bits) : saved(g_inventoryFlags) { g_inventoryFlags |= bits; }
    ~InventoryFlagsScope() throw() { g_inventoryFlags = saved; }
};

#pragma strict_gs_check(push, on)
// FUNCTION: 0x006A72E0
bool CCCreature::HandleMessage_DropItemMessage(unsigned int* msg)
{
    CCItem* item = static_cast<CCItem*>(g_clientExoApp->GetItemById(msg[1]));
    if (item != 0)
    {
        InventoryFlagsScope scope(0x400);
        ItemMove move = ItemLocation::RemoveItemFromItsLocation(item, -1);
        if (move.success)
        {
            stats.Get()->UpdateQuickbarUsable();
            CCItem* old = move.item;
            if (old != 0)
            {
                delete reinterpret_cast<ItemDestructionView*>(old);
            }
            return true;
        }
    }
    return false;
}
#pragma strict_gs_check(pop)


