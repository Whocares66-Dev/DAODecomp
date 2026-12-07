#pragma once

#include "EC/Cutscene/Actor/Action.h"
#include "Gff4/StructReader.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionTogglePhysics : public Actor::Action
{
  public:
    ActionTogglePhysics(Gff4::StructReader *gffStruct, Actor *actor);
    virtual void Update(float dt, float tLocal);
    bool field_0x28;
};
} // namespace Cutscene
} // namespace EC
