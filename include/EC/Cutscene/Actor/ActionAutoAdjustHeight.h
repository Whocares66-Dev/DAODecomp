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
    struct Data
    {
        int field_0x28, pad2C;
        float field_0x30, field_0x34, field_0x38, field_0x3C;
        Data()
        {
            field_0x30 = 0.0f;
            field_0x34 = 0.0f;
            field_0x38 = 0.0f;
        }
    };
    Data data;
};
} // namespace Cutscene
} // namespace EC
