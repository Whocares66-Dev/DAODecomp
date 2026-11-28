#pragma once
// Physics::SCtrlDesc: a character controller description, the type
// IPhysicsScene::CreateController (slot 3) reads (PhysicsScene::CreateController
// 0x00821B40; PhysicsControllerDesc.h is the same layout under its earlier
// name). Vftable slot 1 is GetType: 0 = capsule, 1 = box. Members as
// CCCreature::CreatePhysicsController 0x006B1ED0 writes them on its stack
// local (esp+0x44, the frame 16-aligned): position by movaps at +0x10
// (0x006B20EE), upAxis +0x20 = 2, slope +0x24, skin +0x28, step +0x2C, and
// the capsule's height and radius +0x40, +0x44 (SCtrlCapsuleDesc).
#include "Math/Vector4f.h"

namespace Physics
{
struct SCtrlDesc
{
  public:
    __forceinline SCtrlDesc()
    {
    }
    virtual ~SCtrlDesc()
    {
    } // slot 0; its out-of-line copy 0x0069EDB0 is emitted with CCCreature's unit
    virtual int GetType() = 0; // slot 1: 0 = capsule, 1 = box
    Math::Vector4f position;   // +0x10 (first member: the 16-byte alignment
                               // pads the vfptr to +0x10)
    int upAxis;                // +0x20
    float slope;               // +0x24
    float skin;                // +0x28
    float step;                // +0x2C
    int pad_0030[4];           // +0x30..+0x3F (not char: the exe gives the
                               // stack local no /GS buffer)
};
} // namespace Physics

#include <stddef.h>
typedef char SCtrlDesc_position_at_0x10[offsetof(Physics::SCtrlDesc, position) == 0x10 ? 1 : -1];
typedef char SCtrlDesc_upAxis_at_0x20[offsetof(Physics::SCtrlDesc, upAxis) == 0x20 ? 1 : -1];
typedef char SCtrlDesc_step_at_0x2C[offsetof(Physics::SCtrlDesc, step) == 0x2C ? 1 : -1];
