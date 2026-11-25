#include "CCCreature.h"


// FUNCTION: 0x0069E9A0
bool CCCreature::BuildUnequipSoundKey(void* event, void* key, int right)
{
    unsigned int* k = (unsigned int*)key;
    k[0] = 3;
    k[1] = 0x8dfc4c37;
    k[2] = GetHandWeaponSoundMaterial(event, (unsigned char*)&right);
    return true;
}
