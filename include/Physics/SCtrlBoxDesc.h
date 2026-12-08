#pragma once
// Physics::SCtrlBoxDesc: box controller description (SCtrlDesc::GetType 1). The name follows SCtrlCapsuleDesc
// (INFERRED: the exe builds no box description, so it has no vftable or RTTI name for it).
// PhysicsScene::CreateController 0x00821B40 reads the half extents at +0x40 for type 1.
#include "Physics/SCtrlDesc.h"

namespace Physics
{
struct SCtrlBoxDesc : public SCtrlDesc
{
  public:
    virtual int GetType()
    {
        return 1;
    }
    Math::Vector4f extents; // +0x40
};
} // namespace Physics

typedef char SCtrlBoxDesc_extents_at_0x40[offsetof(Physics::SCtrlBoxDesc, extents) == 0x40 ? 1 : -1];
