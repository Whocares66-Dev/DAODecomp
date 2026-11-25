#include "CCObject.h"
// Candidate for 0x00699F30 CCObject::PlayAnimation.

#include "SmartData/Attribute.h"
#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)
// SmartObject occupies +0x18 through +0x6F in the CCObject constructors.
namespace SmartData {
}


// FUNCTION: 0x00699F30
void CCObject::PlayAnimation(unsigned int animId)
{
    Play(animId, 1.0f, -2.0f, 1);
}


