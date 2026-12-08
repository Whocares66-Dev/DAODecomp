#pragma once
#include "AnimEvent.h"

// The animation event record as the animation manager queues it (TakeEventsFor 0x0080F380 compares
// owner with the owner id).
class AnimationEvent : public AnimEvent
{
  public:
    int GetAnimationId();
};
