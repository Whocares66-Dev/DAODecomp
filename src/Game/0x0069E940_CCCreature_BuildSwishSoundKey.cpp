#include "CCCreature.h"


// FUNCTION: 0x0069E940
bool CCCreature::BuildSwishSoundKey(void* event, unsigned int* key)
{
    key[0] = 3;
    key[1] = 0xa3347e2b;
    key[2] = GetHandWeaponSoundMaterial(event, (unsigned char*)0);
    return true;
}
