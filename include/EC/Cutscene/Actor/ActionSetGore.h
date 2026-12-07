#pragma once
#include <windows.h>

#include "EC/Cutscene/Actor/Action.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionSetGore : public Actor::Action
{
  public:
    ActionSetGore(Gff4::StructReader *gffStruct, Actor *actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    float unk28;
};
} // namespace Cutscene
} // namespace EC
