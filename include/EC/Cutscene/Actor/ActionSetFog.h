#pragma once

#include "EC/Cutscene/Actor/Action.h"
#include "Gff4/StructReader.h"

struct __declspec(align(16)) FogVector
{
    union {
        __m128 value;
        struct
        {
            float x, y, z, w;
        };
    };
    FogVector()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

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
    unsigned char field_0x28; // +0x28
    char pad_0029[0x7];       // +0x29 unproven
    FogVector fog;
    float field_0x40; // +0x40
    float field_0x44; // +0x44
    float field_0x48; // +0x48
};
} // namespace Cutscene
} // namespace EC
