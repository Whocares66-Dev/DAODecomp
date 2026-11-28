#pragma once
// Physics::SCtrlCapsuleDesc: capsule controller description. RTTI base:
// SCtrlDesc (+0). Vftable 0x00B0F418, 2 slots: 0 the base's scalar deleting
// destructor 0x0069E260, 1 GetType 0x004137B0 (Stub::ReturnZero: 0 = capsule).
// Its only object is CCCreature::CreatePhysicsController's stack local
// (0x006B20A5), which writes height +0x40 and radius +0x44 (PhysicsScene::CreateController 0x00821B40 reads them so).
#include "Physics/SCtrlDesc.h"

namespace Physics
{
struct SCtrlCapsuleDesc : public SCtrlDesc
{
  public:
    __forceinline SCtrlCapsuleDesc()
    {
    }
    virtual int GetType()
    {
        return 0;
    } // slot 1, 0x004137B0 (Stub::ReturnZero)
    float height; // +0x40
    float radius; // +0x44
};
} // namespace Physics

typedef char SCtrlCapsuleDesc_height_at_0x40[offsetof(Physics::SCtrlCapsuleDesc, height) == 0x40 ? 1 : -1];
typedef char SCtrlCapsuleDesc_size[sizeof(Physics::SCtrlCapsuleDesc) == 0x50 ? 1 : -1];
