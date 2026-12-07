#pragma once

#include "EC/Cutscene/Actor/Action.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionOrientationFollowsCurve : public Actor::Action
{
  public:
    ActionOrientationFollowsCurve(Gff4::StructReader *gffStruct, Actor *actor);
    virtual void Update(float dt, float tLocal);
};
} // namespace Cutscene
} // namespace EC
