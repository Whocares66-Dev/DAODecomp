// Candidate for 0x006A62F0 CCCreature::OnAnimEventDeathblowDamage.
#include "CCCreature.h"
#include "MovementAnimController.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x006A62F0
void CCCreature::OnAnimEventDeathblowDamage(AnimEvent* event)
{
    if (!CanBleed())
        return;
    int iVar3 = 0x3f7;
    if (event != 0)
    {
        event = (AnimEvent*)event->value;  // the original reuses the parameter's register for the text
        ECBase::ECString s((const wchar_t*)event);
        int r = s.WideToLongSigned();
        if (r != 0)
            iVar3 = r;
    }
    CGameEffect* effect = new CGameEffect(4);
    if (effect != 0)
    {
        effect->durationType = 1;
        effect->SetInteger(0, iVar3);
        effect->duration = 0;  // duration at +0x2c
        unsigned int id = CGameObject_data.Get();
        CGameEffect::SetCreatorFromObjectId(effect, id);
        AddEffect(effect);
    }
}