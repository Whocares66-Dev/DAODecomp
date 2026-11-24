// Candidate for 0x006A90D0 CCCreature::HasLootableItems.



#include "CCItem.h"
class ItemRepository {
public:
    int CountItemsIf(void* predicate);
};

class StatsObj;

class InventoryObj {
public:
    char pad0[0x28];
    SmartData::Attribute<StatsObj*> stats;     // 0x28
};

class StatsObj {
public:
    char pad0[0x90];
    SmartData::Attribute<int> count;     // 0x90
};

class CCCreature {
public:
    bool HasLootableItems();
    char pad0[0xBE0];
    SmartData::Attribute<ItemRepository*> equipment;  // 0xBE0
    SmartData::Attribute<InventoryObj*> inventory;    // 0xBF0
};

// FUNCTION: 0x006A90D0
bool CCCreature::HasLootableItems()
{
    int n = inventory.Get()->stats.Get()->count.Get();
    if (n > 0)
        return true;
    if (equipment.Get()->CountItemsIf((void*)&CCItem::IsDroppableByte) > 0)
        return true;
    int c = ((ItemRepository*)inventory.Get())->CountItemsIf((void*)&CCItem::IsDroppableByte);
    if (c > 0)
        return true;
    return false;
}
