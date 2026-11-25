// Candidate for 0x0069FFF0 CCCreature::SetMouseOver.

#include "CCCreature.h"
#include "CCPlaceable.h"
#include "CClientExoApp.h"

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0069FFF0
void CCCreature::SetMouseOver(int value)
{
    unk42F = (unsigned char)value;
    UpdateGlow();
    CCPlaceable* bag = g_clientExoApp->GetPlaceableById(bodyBagId);
    if (bag != 0 && bag->isBodyBag != 0)
    {
        bag->SetMouseOver(value);
    }
}
