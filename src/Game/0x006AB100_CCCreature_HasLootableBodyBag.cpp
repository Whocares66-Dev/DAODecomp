#include "ItemLocation.h"
#include "CCPlaceable.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
#include "dao_vc8_intrin.h"

// Candidate for 0x006AB100 CCCreature::HasLootableBodyBag.

class ItemLocation;






extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x006AB100
bool CCCreature::HasLootableBodyBag()
{
    if (!IsDead())
        return false;

    unsigned int id = bodyBagId;
    CClientExoApp* app = g_clientExoApp;
    CCPlaceable* bag = app->GetPlaceableById(id);
    if (bag == 0) {
        _ReadWriteBarrier();
        return false;
    }
    if (!bag->GetAction(0)) {
        _ReadWriteBarrier();
        return false;
    }
    if (!HasLootableItems()) {
        ItemLocation* inventory = bag->inventory.Get();
        if (inventory->ItemLocation::GetItemCount() == 0)
            return false;
    }
    return true;
}
