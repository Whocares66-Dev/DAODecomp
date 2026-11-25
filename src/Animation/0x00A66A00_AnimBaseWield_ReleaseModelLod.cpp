class AnimModelLods {
public:
    void FUN_00A67CF0(int lod);
};

#include "AnimBase.h"
#include "AnimBaseWield.h"


// FUNCTION: 0x00A66A00
void AnimBaseWield::ReleaseModelLod(int lod)
{
    AnimBase::ReleaseModelLod(lod);
    AnimModelLods** p = weaponLods;
    for (int i = 2; i != 0; --i) {
        (*p)->FUN_00A67CF0(lod);
        ++p;
    }
}
