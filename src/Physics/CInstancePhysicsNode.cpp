#include "CInstancePhysicsNode.h"
// From src/Physics/0x0052D5E0_CInstancePhysicsNode_CInstancePhysicsNode.cpp
// FUNCTION: 0x0052D5E0
CInstancePhysicsNode::CInstancePhysicsNode(Physics::ISimulatable *owner, const Math::Vector3f &p, const void *q)
    : unk4(0), owner(owner)
{
    __declspec(align(16)) Math::Vector3f v;
    v.x = p.x;
    v.y = p.y;
    v.z = p.z;
    Math::Matrix4x4f::FromQuaternionTranslation(&worldRows[0], q, &v);
}

// From src/Physics/0x0052D670_CInstancePhysicsNode_GetWorldMatrix.cpp
// FUNCTION: 0x0052D670
void CInstancePhysicsNode::GetWorldMatrix(void *outMatrix)
{
    __m128 *out = (__m128 *)outMatrix;
    out[0] = worldRows[0];
    out[1] = worldRows[1];
    out[2] = worldRows[2];
    out[3] = worldRows[3];
}

// From src/Physics/0x0097B350_CInstancePhysicsNode_ClearPhysicsActor.cpp
// FUNCTION: 0x0097B350
void CInstancePhysicsNode::ClearPhysicsActor()
{
    unk4 = 0;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CInstancePhysicsNode::MarkPhysicsMoved()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CInstancePhysicsNode::Update()
{
}

// folded in the exe with the shared mov eax,[ecx+4] getter (0x00A222A0)
Physics::PhysicsActor *CInstancePhysicsNode::GetPhysicsActor()
{
    return unk4;
}

// the exe folds this trivial body with Stub::GetDword_0x50 (0x00875220)
Physics::ISimulatable *CInstancePhysicsNode::GetOwnerSimulatable()
{
    return owner;
}
