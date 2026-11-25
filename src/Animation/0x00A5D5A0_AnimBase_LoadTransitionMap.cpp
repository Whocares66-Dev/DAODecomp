class AnimTbi {
public:
    static AnimTbi* Acquire(void* name);
};

#include "AnimBase.h"


// FUNCTION: 0x00A5D5A0
void AnimBase::LoadTransitionMap(void* name)
{
    AnimTbi* tbi = AnimTbi::Acquire(name);
    if (transitionMap != 0) {
        ReleaseTransitionMap();
    }
    transitionMap = tbi;
}
