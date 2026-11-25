// Candidate for 0x00A67180 AnimBaseWield::SetFlaggedMeshValue.

#include "AnimModelLods.h"
#include "AnimBase.h"
#include "AnimBaseWield.h"



// FUNCTION: 0x00A67180
bool AnimBaseWield::SetFlaggedMeshValue(int v)
{
    bool result = true;
    AnimModelLods** p = weaponLods;
    int n = 2;
    do {
        if (*p != 0 && (*p)->currentModel != 0) {
            bool ok = AnimBase::SetMeshes28((*p)->currentModel, v);
            result = result & ok;
        }
        ++p;
        --n;
    } while (n != 0);
    bool r = AnimBase::SetFlaggedMeshValue(v);
    r &= result;
    return r;
}
