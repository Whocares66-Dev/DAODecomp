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
    Math::Matrix4x4f *GetLocalPose(Math::Matrix4x4f *__restrict out);
    void CopyCommonFieldsTo(ShapePrototype *dest);
    int kind;
    ECBase::ECString name8; // shape name
    int pad1[3];
    // Positions copy as Math::Vector4f (memcpy behind a self check), rotations member-wise as
    // Quaternions (SetPose 0x0081B3D0, CopyCommonFieldsTo 0x0081B7B0); GetLocalPose 0x0081B420
    // builds the local and pose matrices from them.
    Math::Vector4f v30;
    Quaternion v40;
    Math::Vector4f v50;
    Quaternion v60;
    bool b70;
    bool b71;
    ECBase::ECString name74; // physics material name
    Math::Matrix4x4f m90;
    unsigned collisionMask, collisionGroup;
    float volume;
    bool allowEmitterSpawn;
};
} // namespace Physics
