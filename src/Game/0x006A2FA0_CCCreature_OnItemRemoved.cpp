#include "CCCreature.h"
#include "CCParty.h"

extern unsigned int g_inventoryFlags;

class InventoryFlagScope {
public:
    unsigned int saved;
    InventoryFlagScope(unsigned int bits)
    {
        saved = g_inventoryFlags;
        g_inventoryFlags = g_inventoryFlags | bits;
    }
    ~InventoryFlagScope()
    {
        g_inventoryFlags = saved;
    }
};

// FUNCTION: 0x006A2FA0
void CCCreature::OnItemRemoved(void* item)
{
    if (GetParty() != 0)
    {
        unsigned int id = CGameObject_data.Get();
        if (!GetParty()->IsInParty(id))
        {
            InventoryFlagScope scope(2);
            ItemPossessor::OnItemRemoved(item);
            return;
        }
    }
    ItemPossessor::OnItemRemoved(item);
}