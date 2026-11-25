// Candidate for 0x006A6400 CCCreature::FindAbilityItem.
#include "CCCreature.h"
#include "Inventory.h"
#include "Backpack.h"
#include "CCItem.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x006A6400
void* CCCreature::FindAbilityItem(int abilityId, ECBase::ECString* tag, bool allowAny)
{
    void* fallback = 0;
    ItemLocation* loc = inventory.Get()->backpack.Get();
    unsigned int count = loc->ItemLocation::GetItemCount();
    for (unsigned int i = 0; i < count; ++i)
    {
        CCItem* item = loc->GetItemByIndex(i);
        if (item != 0 && item->abilityId.Get() == (unsigned int)abilityId)
        {
            if (tag->size() == 0)
                return item;
            if (item->tagText.EqualsNoCase(tag))
                return item;
            if (fallback == 0)
                fallback = item;
        }
    }
    if (!allowAny && fallback != 0)
        return fallback;
    return 0;
}