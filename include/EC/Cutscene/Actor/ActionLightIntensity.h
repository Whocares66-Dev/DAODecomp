#pragma once

#include "EC/Cutscene/Actor/Action.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionLightIntensity : public Actor::Action
{
  public:
    ActionLightIntensity(void *gffStruct, void *actor);
    virtual ~ActionLightIntensity()
    {
    }
    virtual void Update(float dt, float tLocal);
};
} // namespace Cutscene
} // namespace EC
