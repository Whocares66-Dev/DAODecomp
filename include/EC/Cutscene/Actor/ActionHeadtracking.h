#pragma once

#include "EC/Cutscene/Actor/Action.h"
#include "LookAt.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionHeadtracking : public Actor::Action
{
  public:
    ActionHeadtracking(Gff4::StructReader *reader, Actor *actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual bool WantsSubsteps();
    unsigned int targetActorId;
    float turnSpeed;
    bool realignStart, realignCont;
    union {
        float lookAtTime;
    };
};
} // namespace Cutscene
} // namespace EC
