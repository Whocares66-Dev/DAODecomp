#pragma once
#include "dao_vc8_intrin.h"

#include "EC/Cutscene/Actor/Action.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionMoveSpline : public Actor::Action
{
  public:
    ActionMoveSpline(Gff4::StructReader *gffStruct, Actor *actor);
    virtual void Update(float dt, float tLocal);
};
} // namespace Cutscene
} // namespace EC
