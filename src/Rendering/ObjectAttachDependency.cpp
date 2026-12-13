// The original translation unit of the object 0x00568C70..0x00568F20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/NodeAttachDependency.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Math/Float4.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"
#include <xmmintrin.h>

// FUNCTION: 0x00568C70
void GraphicsStructures::ObjectAttachDependency::GetMemoryFootprint(int *total, int *other)
{
    *total = 0;
    *other = 0;
    *total += sizeof(*this);
}

// FUNCTION: 0x00568C90
void GraphicsStructures::ObjectAttachDependency::OnAttached()
{
    if (Object *attachedTo = target)
    {
        if (Object *child = follower)
        {
            attachedTo->OnObjectAttached(child);
        }
    }
}

// FUNCTION: 0x00568CB0
void GraphicsStructures::ObjectAttachDependency::OnDetached()
{
    if (Object *attachedTo = target)
    {
        attachedTo->RemoveRemoteMaterial(follower);
    }
}

// From
// src/Rendering/0x00568CF0_GraphicsStructures_NodeAttachDependency_Update.cpp
// FUNCTION: 0x00568CF0
bool GraphicsStructures::NodeAttachDependency::Update()
{
    targetNode->EnsureTransformsUpdated();
    followerNode->CopyLocalTransformFrom(targetNode);
    return true;
}

// From
// src/Rendering/0x00568D10_GraphicsStructures_NodeAttachDependency_GetMemoryFootprint.cpp
// FUNCTION: 0x00568D10
void GraphicsStructures::NodeAttachDependency::GetMemoryFootprint(int *total, int *other)
{
    *total = 0;
    *other = 0;
    *total += sizeof(*this);
}

void GraphicsStructures::Dependency::OnAttached()
{
}

void GraphicsStructures::Dependency::OnDetached()
{
}

// From src/Core/0x00568D30_Math_Vector4f_AddHomogeneous.cpp
// FUNCTION: 0x00568D30
Math::Vector4f *Math::Vector4f::AddHomogeneous(const Float4 *other)
{
    Math::Vector4f tmp(other->x, other->y, other->z, other->w);
    NormalizeW();
    tmp.NormalizeW();
    const float keepW = w;
    _mm_store_ps(&x, _mm_add_ps(_mm_load_ps(&x), tmp.v));
    w = keepW;
    return this;
}

// From src/Rendering/0x00568D90_GraphicsStructures_Dependency_Detach.cpp
// FUNCTION: 0x00568D90
void GraphicsStructures::Dependency::Detach()
{
    if (target)
        target->RemoveDependent(this);
    Clear();
}

// FUNCTION: 0x00568DB0
bool GraphicsStructures::ObjectAttachDependency::Update()
{
    if (appliedThisFrame)
    {
        return true;
    }
    appliedThisFrame = true;
    if (targetNode == 0)
    {
        return false;
    }
    Math::Vector4f pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    pos.w = 1.0f;
    __declspec(align(16)) Quaternion rot(0.0f, 0.0f, 0.0f, 1.0f);
    const bool updated = targetNode->EnsureTransformsUpdated();
    targetNode->GetWorldTranslation(&pos.x);
    targetNode->GetWorldRotation(&rot);
    if (Math::VectorUA4f::NotEqualsHomogeneous(&offsetTranslation.x, &Math::Vector4f::UnitW()->x))
    {
        __declspec(align(16)) Math::Float4 out;
        if (Math::VectorUA4f::NotEquals4(&rot.x, &Quaternion::UnitW()->x))
        {
            pos.AddHomogeneous(Quaternion::RotateVector4(&out, &rot, &offsetTranslation));
        }
        else
        {
            pos.AddHomogeneous(&offsetTranslation);
        }
    }
    if (Math::VectorUA4f::NotEquals4(&offsetRotation.x, &Quaternion::UnitW()->x))
    {
        Quaternion product;
        rot = *Quaternion::Multiply(&product, rot, offsetRotation);
    }
    follower->SetPlace(&pos);
    follower->SetOrientation(&rot);
    return updated;
}

// FUNCTION: 0x00568EF0
void GraphicsStructures::ObjectAttachDependency::SetTarget(Object *target)
{
    this->target = target;
    if (target != 0)
    {
        follower->SetCrustFollowedObject(target);
        if (ObjectNode *node = this->target->FindNodeByName(&targetNodeName))
        {
            targetNode = node;
        }
    }
}
