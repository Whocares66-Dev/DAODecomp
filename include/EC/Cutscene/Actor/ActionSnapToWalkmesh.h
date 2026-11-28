#pragma once

#include "EC/Cutscene/Actor/Action.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionSnapToWalkmesh : public Actor::Action
{
  public:
    ActionSnapToWalkmesh(void *gffStruct, void *actor);
    virtual void Update(float dt, float tLocal);
};
} // namespace Cutscene
} // namespace EC
