// AnimationEvent::GetAnimationId (0x00694C40) and AnimationRequest::AnimationRequest (0x00694CB0),
// split from src/GameModes/GameMode.cpp (GOG boundary: immediately after GameMode.obj at 0x00694C20,
// immediately before CCObject::SetId at 0x00694CD0).

#include "PCH/GamePCH.h"
#include "AnimationEvent.h"
#include "GdaTables.h"
#include "AnimationRequest.h"

// FUNCTION: 0x00694C40
int AnimationEvent::GetAnimationId()
{
    return GdaTables::GetAnimId(this->name18);
}

// FUNCTION: 0x00694CB0
AnimationRequest::AnimationRequest()
{
    speed = 1.0f;
    state = 0;
    animId = 0;
    durationMs = 0;
    flag = 0;
    counter = 0;
}
