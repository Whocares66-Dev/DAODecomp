#include "AnimModelLods.h"

#include "AnimBase.h"


// FUNCTION: 0x00A5CAE0
void AnimBase::SetUnavailableLevels(unsigned int levels)
{
    if (unavailableLevels != levels) {
        if (modelLods != 0) {
            modelLods->ReleaseCurrentLodsInMask(levels);
        }
        unavailableLevels = levels;
    }
}
