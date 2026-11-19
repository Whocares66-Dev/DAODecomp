#include <xmmintrin.h>

namespace Math {
struct Vector3f { float x, y, z; };
struct Matrix4x4f {
    static void FromQuaternionTranslation(void* dst, const void* q, const Vector3f* t);
};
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

// FUNCTION: 0x0052D5E0
CInstancePhysicsNode::CInstancePhysicsNode(CInstance* owner, const Math::Vector3f& p, const void* q)
    : unk4(0), unk50(owner)
{
    __declspec(align(16)) Math::Vector3f v;
    v.x = p.x;
    v.y = p.y;
    v.z = p.z;
    Math::Matrix4x4f::FromQuaternionTranslation(&worldRows[0], q, &v);
}
