#pragma once

#include "EC/Cutscene/Actor/Action.h"
#include "Gff4/StructReader.h"
#include "Math/Vector4f.h"

namespace EC
{
namespace Cutscene
{
class Actor::ActionSetFog : public Actor::Action
{
  public:
    virtual void Update(float dt,
                        float tLocal); // override slot 1, matched, 0x007CE6F0
    virtual void Reset();              // override slot 2, matched, 0x007CD3F0
    ActionSetFog(Gff4::StructReader *gffStruct, Actor *actor);
    unsigned char enabled; // +0x28
    Math::Vector4f fog;    // +0x30
    float intensity;       // +0x40
    float cap;             // +0x44
    float zenith;          // +0x48
};
} // namespace Cutscene
} // namespace EC
