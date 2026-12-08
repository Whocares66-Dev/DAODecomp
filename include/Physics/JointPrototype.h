#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>
#include <string>

namespace Physics
{
class PhysicsActor;
class Joint;
struct __declspec(align(16)) JointVec3
{
    union {
        __m128 v;
        struct
        {
            float x, y, z, w;
        };
    };
    inline JointVec3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }
    inline JointVec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_)
    {
    }
    inline JointVec3 &operator=(const JointVec3 &o)
    {
        v = o.v;
        return *this;
    }
    inline operator const __m128 &() const
    {
        return v;
    }
    inline operator __m128 &()
    {
        return v;
    }
};

struct JointPrototype : public Graphics::IMemoryFootprint
{
  public:
    JointPrototype();
    JointPrototype(const ECBase::ECString &name);
    JointPrototype(const std::wstring &name);
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int *size,
                                    int *other) = 0; // 0x005AF290 (out-of-line body)
    virtual Joint *CreateJoint(PhysicsActor *, PhysicsActor *) = 0;
    virtual JointPrototype *Clone() = 0;
    void CopyCommonFieldsTo(JointPrototype *dest);
    JointPrototype *ScalarDeletingDtor(unsigned flags);

    JointVec3 localNormalA, localNormalB;
    JointVec3 localAxisA, localAxisB;
    JointVec3 localAnchorA, localAnchorB;
    float maxForce, maxTorque;
    bool collisionEnabled;
    ECBase::ECString name;
};
} // namespace Physics
