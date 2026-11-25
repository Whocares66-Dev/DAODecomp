#include "CCCreature.h"
#include "CCParty.h"

extern unsigned int g_inventoryFlags;

struct InventoryFlagGuard {
    unsigned int saved;
    InventoryFlagGuard() {
        g_inventoryFlags = (saved = g_inventoryFlags) | 2;
    }
    ~InventoryFlagGuard() {
        g_inventoryFlags = saved;
    }
};

// FUNCTION: 0x006A2EE0
void CCCreature::OnItemAdded(void* item)
{
    if (GetParty() != 0)
    {
        unsigned int id = CGameObject_data.Get();
        if (GetParty()->IsInParty(id))
        {
            ItemPossessor::OnItemAdded(item);
            return;
        }
    }
    InventoryFlagGuard guard;
    ItemPossessor::OnItemAdded(item);
}