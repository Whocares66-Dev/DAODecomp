#include "PCH/AnimationPCH.h"
#include "AnimBaseHead.h"

// FUNCTION: 0x00A69960
AnimBaseHead::AnimBaseHead()
{
    flags |= 4;
}

// FUNCTION: 0x00A69980
AnimBaseHead::~AnimBaseHead()
{
    AnimBaseWield::Unload();
}
