#include <xmmintrin.h>

namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode() {}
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
    virtual void GetWorldMatrix(void* outMatrix);
    virtual void GetPhysicsActor();
    virtual void GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void Update();
    int pad0[3];
    __m128 worldRows[4];
};

// FUNCTION: 0x0052D670
void CInstancePhysicsNode::GetWorldMatrix(void* outMatrix)
{
    __m128* out = (__m128*)outMatrix;
    out[0] = worldRows[0];
    out[1] = worldRows[1];
    out[2] = worldRows[2];
    out[3] = worldRows[3];
}
