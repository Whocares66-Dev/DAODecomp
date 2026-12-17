#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include "Math/Matrix4x4f.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include <xmmintrin.h>
#include <new>

namespace Physics
{
class ShapePrototype : public Graphics::IMemoryFootprint
{
  public:
    ShapePrototype();
    ShapePrototype(int kind, const Math::Vector4f &position, const Quaternion &rotation);
    virtual ~ShapePrototype();
    virtual void GetMemoryFootprint(int *size, int *other);
    virtual ShapePrototype *Clone();
    void SetPose(const Math::Vector4f &position, const Quaternion &rotation);
    Math::Matrix4x4f GetLocalPose();
    void CopyCommonFieldsTo(ShapePrototype *dest);
    int kind;
    ECBase::ECString name8; // shape name
    int pad1[3];
    // The shape's placement (constructor 0x0052D160; a capsule's position is its centre offset along z,
    // SetShapeRadius 0x005AF750) and the pose SetPose 0x0081B3D0 stores; GetLocalPose 0x0081B420 caches
    // pose * placement in localPose. Positions copy as Math::Vector4f (memcpy behind a self check),
    // rotations member-wise as Quaternions (CopyCommonFieldsTo 0x0081B7B0).
    Math::Vector4f position;     // +0x30
    Quaternion rotation;         // +0x40
    Math::Vector4f posePosition; // +0x50
    Quaternion poseRotation;     // +0x60
    // +0x70: set by the constructor and SetPose 0x0081B3D0; GetLocalPose 0x0081B420
    // recomputes localPose only while it is set
    bool localPoseDirty;
    bool hasMaterialName;
    ECBase::ECString materialName; // the physics material name; hasMaterialName is set with it
    Math::Matrix4x4f localPose;    // +0x90
    unsigned collisionMask, collisionGroup;
    float volume;
    bool allowEmitterSpawn;
};
} // namespace Physics
