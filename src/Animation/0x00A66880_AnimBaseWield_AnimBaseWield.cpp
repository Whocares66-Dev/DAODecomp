// Candidate for 0x00A66880 AnimBaseWield::AnimBaseWield.


#include "AnimModelLods.h"

#include "AnimBase.h"
#include "AnimBaseWield.h"


// FUNCTION: 0x00A66880
AnimBaseWield::AnimBaseWield() : AnimBase()
{
    flags = flags | 2;
    for (int i = 0; i < 2; ++i) {
        weaponLods[i] = new AnimModelLods(this);
        weaponAttachIndex[i] = -1;
    }
}
