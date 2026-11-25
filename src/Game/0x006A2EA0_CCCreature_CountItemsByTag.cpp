#include "CCCreature.h"
#include "Inventory.h"
#include "Equipment.h"

// FUNCTION: 0x006A2EA0
int CCCreature::CountItemsByTag(void* tag)
{
    int a = inventory.Get()->CountByTag(*static_cast<const ECBase::ECString*>(tag));
    int b = equipment.Get()->CountByTag(*static_cast<const ECBase::ECString*>(tag));
    return a + b;
}