#include "CCObject.h"
#include "AnimBase.h"

// FUNCTION: 0x00695380
void CCObject::SetAnimationPaused(unsigned char paused)
{
    AnimBase* a = GetAnimation();
    a->SetAnimationPaused(paused);
}