#pragma once
#include "AnimEvent.h"

// The animation event record as the animation manager queues it (TakeEventsFor 0x0080F380 compares
// owner with the owner id).
class AnimationEvent : public AnimEvent
{
  public:
    AnimationEvent(unsigned int owner, const wchar_t *name, double time, const wchar_t *value, int type)
        : AnimEvent(owner, name, time, value, type)
    {
    }
    ~AnimationEvent()
    {
    }
    int GetAnimationId();
};
