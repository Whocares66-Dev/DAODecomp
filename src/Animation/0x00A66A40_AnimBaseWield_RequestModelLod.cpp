#include "AnimModelLods.h"
class AnimModelLods;

#include "AnimBase.h"
#include "AnimBaseWield.h"



// FUNCTION: 0x00A66A40
void AnimBaseWield::RequestModelLod(int lod, bool keep, bool async)
{
    AnimBase::RequestModelLod(lod, keep, async);
    AnimModelLods** p = weaponLods;
    for (int i = 2; i != 0; --i) {
        (*p)->FUN_00A686E0(lod, keep, async);
        ++p;
    }
}
