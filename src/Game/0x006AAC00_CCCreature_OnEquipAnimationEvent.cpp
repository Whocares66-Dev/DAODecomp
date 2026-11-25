#include "CCCreature.h"


// FUNCTION: 0x006AAC00
bool CCCreature::OnEquipAnimationEvent(void* event)
{
    HandleEquipAnimationEvent(*(unsigned int*)event);
    return true;
}
