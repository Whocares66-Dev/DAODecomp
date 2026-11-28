#pragma once
// Physics::PhysicsControllerDesc (runtime hierarchy: Physics::SCtrlDesc /
// SCtrlCapsuleDesc), layout proven by Physics::PhysicsScene::CreateController
// (0x00821B40).
#include "Math/Vector3.h"
#include <stddef.h>

namespace Physics
{
class PhysicsControllerDesc
{
  public:
    virtual ~PhysicsControllerDesc(); // slot 0
    virtual int GetType();            // slot 1: 0 = capsule, 1 = box
    char pad_0004[0xC];               // +0x04..+0x0F
    ::Vector3 pos;                    // +0x10
    int unk1C;                        // +0x1C
    int upAxis;                       // +0x20
    float slope;                      // +0x24
    float skin;                       // +0x28
    float step;                       // +0x2C
    char pad_0030[0x10];              // +0x30..+0x3F
    ::Vector3 extents;                // +0x40 (capsule: x = height, y = radius; box: extents)
    float height;                     // +0x4C
};
} // namespace Physics

typedef char PhysicsControllerDesc_off_pos[offsetof(Physics::PhysicsControllerDesc, pos) == 0x10 ? 1 : -1];
typedef char PhysicsControllerDesc_off_upAxis[offsetof(Physics::PhysicsControllerDesc, upAxis) == 0x20 ? 1 : -1];
typedef char PhysicsControllerDesc_off_extents[offsetof(Physics::PhysicsControllerDesc, extents) == 0x40 ? 1 : -1];
