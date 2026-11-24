#include "../../include/AnimationEvent.h"
#include "ECBase/ECString.h"



class GdaTables {
public:
    static int __cdecl GetAnimId(const ECBase::ECString& name);
};

// From src/Animation/0x00694C40_AnimationEvent_GetAnimationId.cpp
// FUNCTION: 0x00694C40
int AnimationEvent::GetAnimationId()
{
    return GdaTables::GetAnimId(this->name18);
}
