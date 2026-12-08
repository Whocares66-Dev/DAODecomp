#pragma once

#include "EC/Cutscene/Actor/Action.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionAutoAdjustHeight : public Actor::Action
{
  public:
    ActionAutoAdjustHeight(Gff4::StructReader *gffStruct, Actor *actor);
    virtual void Update(float dt, float tLocal);
    // +0x30 (16-aligned after Action's 0x28 bytes): added to the actor's stage-local position by Update
    // (0x007D1280); the constructor (0x007DD0D0) zeroes x, y, z, then sets z to the party leader's height - 1.75.
    Math::Vector4f offset;
};
} // namespace Cutscene
} // namespace EC
