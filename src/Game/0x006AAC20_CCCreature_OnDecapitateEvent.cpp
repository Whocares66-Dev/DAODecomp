// Candidate for 0x006AAC20 CCCreature::OnDecapitateEvent.

#include "CCCreature.h"
#include "CAppearance.h"


// FUNCTION: 0x006AAC20
bool CCCreature::OnDecapitateEvent(void* event)
{
    appearance->decapitated = 1;
    CAppearance* ap = appearance;
    AnimBase* model = GetAnimation();
    CAppearance::UpdateHeadPartVisibility(ap, model);
    return true;
}
