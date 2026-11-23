#pragma once
#include "Graphics/IMemoryFootprint.h"
#include <xmmintrin.h>
#include <string>

namespace Physics {
class ActorRef;
struct JointPrototype : public Graphics::IMemoryFootprint {
public:
    JointPrototype();
    JointPrototype(const std::wstring& name);
    virtual ~JointPrototype();
    virtual void GetMemoryFootprint(int*, int*);
    virtual void* CreateJoint(ActorRef*, ActorRef*) = 0;
    virtual JointPrototype* Clone() = 0;
    void CopyCommonFieldsTo(void* dest);

    __m128 localAxisA, localAxisB;
    __m128 localNormalA, localNormalB;
    __m128 localAnchorA, localAnchorB;
    float maxForce, maxTorque;
    bool collisionEnabled;
    std::wstring name;
};
}
