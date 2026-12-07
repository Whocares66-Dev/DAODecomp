#pragma once

#include "EC/Cutscene/Actor/Action.h"
#include "Gff4/StructReader.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionChangeVisibility : public Actor::Action
{
  public:
    ActionChangeVisibility(Gff4::StructReader *gffStruct, Actor *actor);
    virtual ~ActionChangeVisibility();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    bool visible;
};
} // namespace Cutscene
} // namespace EC
