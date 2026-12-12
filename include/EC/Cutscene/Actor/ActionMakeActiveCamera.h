#pragma once

#include "EC/Cutscene/Actor/Action.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionMakeActiveCamera : public Actor::Action
{
  public:
    virtual void Update(float dt,
                        float tLocal); // override slot 1, matched, 0x007D11E0
    ActionMakeActiveCamera(Gff4::StructReader *gffStruct, Actor *actor);
    int cameraActorId; // +0x28
};
} // namespace Cutscene
} // namespace EC
