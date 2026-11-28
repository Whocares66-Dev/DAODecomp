#pragma once

#include "EC/Cutscene/Actor/Action.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionOrientationFollowsCurve : public Actor::Action
{
  public:
    ActionOrientationFollowsCurve(void *gffStruct, void *actor);
    virtual ~ActionOrientationFollowsCurve()
    {
    }
    virtual void Update(float dt, float tLocal);
};
} // namespace Cutscene
} // namespace EC
