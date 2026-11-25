#include "CCObject.h"
#include "CCCreature.h"


// FUNCTION: 0x006A93F0
void CCCreature::HandleEmptiedBodyBag(bool param)
{
    RemoveInteractiveEffect();
    SetObjectInteractive(false);
    if (param)
    {
        bodyBagId = 0xffffffff;
    }
    if (CanCorpseDecay())
    {
        SetDecayDelay(0);
    }
}
