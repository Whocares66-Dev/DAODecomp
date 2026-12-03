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
    ActionHeadtracking(Gff4::StructReader *reader, void *actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual bool WantsSubsteps();
    unsigned int field_0x28;
    float field_0x2C;
    bool field_0x30, field_0x31;
    union {
        float field_0x34;
        float unk34;
    };
};
} // namespace Cutscene
} // namespace EC
