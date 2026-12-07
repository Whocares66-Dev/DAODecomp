#pragma once

#include "EC/Cutscene/Actor/Action.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionSkipMarker : public Actor::Action
{
  public:
    ActionSkipMarker(Gff4::StructReader *gffStruct, Actor *actor);
};
} // namespace Cutscene
} // namespace EC
