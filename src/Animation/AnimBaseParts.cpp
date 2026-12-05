#include "PCH/AnimationPCH.h"
#include "AnimBaseParts.h"

// FUNCTION: 0x00A698C0
AnimBaseParts::AnimBaseParts()
{
    flags |= 8;
}

// FUNCTION: 0x00A698E0
AnimBaseParts::~AnimBaseParts()
{
    AnimBaseWield::Unload();
}
