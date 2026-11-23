#pragma once
#include "Math/Matrix4x4f.h"
#include <xmmintrin.h>

namespace Math {
struct Vector3f { float x, y, z; };

}
class NxActor;
class CInstance;
namespace Physics {
class __declspec(novtable) ISimulatableNode {
public:
    virtual ~ISimulatableNode();
    virtual void GetWorldMatrix(void* outMatrix) = 0;
    virtual void GetPhysicsActor() = 0;
    virtual void GetOwnerSimulatable() = 0;
    virtual void ClearPhysicsActor() = 0;
    virtual void MarkPhysicsMoved() = 0;
    virtual void Update() = 0;
};
}
class CInstancePhysicsNode : public Physics::ISimulatableNode {
public:
    CInstancePhysicsNode(CInstance* owner, const Math::Vector3f& p, const void* q);
    virtual void GetWorldMatrix(void* outMatrix);
    virtual void GetPhysicsActor();
    virtual void GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void Update();
    NxActor* unk4;
    int pad8[2];
    __m128 worldRows[4];
    CInstance* unk50;
};

// Preserve legacy callers while using the canonical float-pointer declaration.
#define FromQuaternionTranslation(out, q, t) FromQuaternionTranslation( \
    reinterpret_cast<float*>(out), \
    const_cast<float*>(reinterpret_cast<const float*>(q)), \
    reinterpret_cast<float*>(t))
