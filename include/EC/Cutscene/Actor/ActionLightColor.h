#pragma once

#include "EC/Cutscene/Actor/Action.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionLightColor : public Actor::Action
{
  public:
    ActionLightColor(Gff4::StructReader *gffStruct, Actor *actor);
    // The destructor is the implicit one
    virtual void Update(float dt, float tLocal);
};
} // namespace Cutscene
} // namespace EC
