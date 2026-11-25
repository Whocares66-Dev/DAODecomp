// Candidate for 0x0069E7B0 CCCreature::GetHandWeaponSoundMaterial.

#include "CCCreature.h"


// FUNCTION: 0x0069E7B0
unsigned int CCCreature::GetHandWeaponSoundMaterial(void* event, unsigned char* hand)
{
    unsigned char isMain;
    if (hand != 0)
    {
        isMain = *hand;
    }
    else
    {
        isMain = SwingIsMainHand(event);
    }
    if (isMain != 0)
    {
        return mainHandSoundMaterial;
    }
    return offHandSoundMaterial;
}
