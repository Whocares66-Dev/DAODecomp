#include "CCCreature.h"


__declspec(noinline) unsigned int CCCreature::GetSurfaceSoundRow()
{
    return surfaceSoundRow & 0xf;
}

// FUNCTION: 0x006A5AD0
bool CCCreature::MakeBodyfallSoundKey(unsigned int *key)
{
    key[0] = 1;
    key[1] = field934;
    key[2] = GetSurfaceSoundRow();
    key[3] = unk930;
    return true;
}
