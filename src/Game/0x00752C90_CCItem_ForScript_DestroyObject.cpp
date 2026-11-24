// Candidate for 0x00752C90 CCItem::ForScript_DestroyObject.
#include "ItemMove.h"
#include "CCItem.h"

// FUNCTION: 0x00752C90
void CCItem::ForScript_DestroyObject(int param_1)
{
    if (param_1 == 0) {
        ItemLocation::RemoveItemFromItsLocation(this, -1);
    }
    CCObject::ForScript_DestroyObject(param_1);
}
