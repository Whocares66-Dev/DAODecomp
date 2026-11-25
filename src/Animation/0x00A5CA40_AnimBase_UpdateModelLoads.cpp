// Candidate for 0x00A5CA40 AnimBase::UpdateModelLoads. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class AnimModelLods {
public:
    void PollLoads();
};

#include "AnimBase.h"


// FUNCTION: 0x00A5CA40
void AnimBase::UpdateModelLoads()
{
    modelLods->PollLoads();
}
