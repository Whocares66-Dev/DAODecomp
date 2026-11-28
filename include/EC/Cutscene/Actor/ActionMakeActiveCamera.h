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
    ActionMakeActiveCamera(void *gffStruct, void *actor);
    int field_0x28; // +0x28 own, 2 files
};
} // namespace Cutscene
} // namespace EC
