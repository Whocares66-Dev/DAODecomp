// Candidate for 0x00A67230 AnimBaseWield::~AnimBaseWield.

#include "AnimModelLods.h"

#include "AnimBase.h"
#include "AnimBaseWield.h"


// FUNCTION: 0x00A67230
AnimBaseWield::~AnimBaseWield()
{
    Unload();
    for (int i = 0; i < 2; ++i) {
        AnimModelLods* p = weaponLods[i];
        if (p) {
            delete p;
        }
    }
}
