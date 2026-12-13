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
    unsigned int targetActorId; // +0x28
    float turnSpeed;            // +0x2C
    bool realignStart;          // +0x30
    bool realignCont;           // +0x31
    float lookAtTime;           // +0x34
};
} // namespace Cutscene
} // namespace EC
