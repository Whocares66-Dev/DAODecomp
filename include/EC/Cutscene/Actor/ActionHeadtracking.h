#pragma once

#include "EC/Cutscene/Actor/Action.h"

namespace EC { namespace Cutscene {
class LookAt {
public:
    void Enable();
    void SetTurnSpeedMultiplier(float multiplier);
    void SetNeutralOffset(float yaw, float pitch);
    void SetTargetPosition(unsigned char hasTarget, void* position);
    void Apply(float param_1, bool param_2);
};
} }

namespace EC { namespace Cutscene {
class Actor::ActionHeadtracking : public Actor::Action {
public:
    ActionHeadtracking(Gff4::StructReader* reader, void* actor);
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual int WantsSubsteps();
    unsigned int field_0x28; float field_0x2C; bool field_0x30, field_0x31;
    union { float field_0x34; float unk34; };
};
} }
