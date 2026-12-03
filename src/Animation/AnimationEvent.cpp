#include "AnimationEvent.h"
#include "ECBase/ECString.h"

#include "GdaTables.h"

// From src/Animation/0x00694C40_AnimationEvent_GetAnimationId.cpp
// FUNCTION: 0x00694C40
int AnimationEvent::GetAnimationId()
{
    typedef int(__cdecl * GetAnimIdRefFn)(const ECBase::ECString &);
    return reinterpret_cast<GetAnimIdRefFn>(
        static_cast<int(__cdecl *)(const ECBase::ECString *)>(&GdaTables::GetAnimId))(this->name18);
}
