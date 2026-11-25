class AnimModelLods {
public:
    char pad0[0xb4];
    int unkB4;
};

#include "AnimBase.h"


// FUNCTION: 0x00A5D640
void AnimBase::SetOwnerLodLevel(int level)
{
    ownerLodLevel = level;
    if (modelLods != 0) {
        modelLods->unkB4 = level;
    }
}
