#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>
#include <string>

namespace Physics
{
class ActorRef;
struct __declspec(align(16)) JointVec3
{
    union {
        __m128 v;
        struct
        {
            float x, y, z, w;
        };
    };
    __forceinline JointVec3() : x(0.0f), y(0.0f), z(0.0f)
    {
    }
    __forceinline JointVec3(float x_, float y_, float z_) : x(x_), y(y_), z(z_)
    {
    }
    __forceinline JointVec3 &operator=(const JointVec3 &o)
    {
        v = o.v;
        return *this;
    }
    __forceinline operator const __m128 &() const
    {
        return v;
    }
    __forceinline operator __m128 &()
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
    virtual void *CreateJoint(ActorRef *, ActorRef *) = 0;
    virtual JointPrototype *Clone() = 0;
    void CopyCommonFieldsTo(JointPrototype *dest);
    JointPrototype *ScalarDeletingDtor(unsigned flags);

    JointVec3 localAxisA, localAxisB;
    JointVec3 localNormalA, localNormalB;
    JointVec3 localAnchorA, localAnchorB;
    float maxForce, maxTorque;
    bool collisionEnabled;
    ECBase::ECString name;
};
} // namespace Physics
