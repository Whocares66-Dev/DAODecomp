#include "CCCreatureStats.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
// Candidate for 0x006A72E0 CCCreature::HandleMessage_DropItemMessage.

// Supply the missing static member alongside the shared ItemLocation declaration.
#include "ItemMove.h"  // verified class header (tools/adopt.py)

// The first CCItem vtable slot is its deleting destructor.
struct ItemDestructionView {
    virtual ~ItemDestructionView();
};





extern CClientExoApp* g_clientExoApp;
extern int g_inventoryFlags;


class InventoryFlagsScope {
public:
    int saved;
    InventoryFlagsScope(int bits) : saved(g_inventoryFlags) { g_inventoryFlags |= bits; }
    ~InventoryFlagsScope() throw() { g_inventoryFlags = saved; }
};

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


