// Candidate for 0x00A66990 AnimBaseWield::UpdateModelLoads.

class AnimModelLods {
public:
    void PollLoads();
};

#include "AnimBase.h"
#include "AnimBaseWield.h"


// FUNCTION: 0x00A66990
void AnimBaseWield::UpdateModelLoads()
{
    AnimBase::UpdateModelLoads();
    AnimModelLods** p = weaponLods;
    for (int i = 2; i != 0; --i) {
        (*p)->PollLoads();
        ++p;
    }
}
