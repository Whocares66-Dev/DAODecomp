#include "CCCreature.h"
#include "Inventory.h"
#include "Equipment.h"

// FUNCTION: 0x006A2E60
void* CCCreature::FindItemByTag(void* tag)
{
    void* result = inventory.Get()->FindByTag(*static_cast<const ECBase::ECString*>(tag));
    if (result == 0)
    {
        result = equipment.Get()->FindByTag(*static_cast<const ECBase::ECString*>(tag));
    }
    return result;
}