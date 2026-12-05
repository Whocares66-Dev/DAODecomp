// The original translation unit of the object 0x00568C70..0x00568F20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/Object.h"
#include <string.h>
#include "Math/Vector4f.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/NodeAttachDependency.h"
#include "Math/Float4.h"
#include <xmmintrin.h>
#include <math.h>
#include "ECBase/ECString.h"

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
    Object *attachedTo = target;
    if (attachedTo != 0)
    {
        Object *child = follower;
        if (child != 0)
        {
            static_cast<Graphics::IBaseObject *>(attachedTo)->OnObjectAttached(child);
        }
    }
}

// FUNCTION: 0x00568CB0
void GraphicsStructures::ObjectAttachDependency::OnDetached()
{
    Object *attachedTo = target;
    if (attachedTo != 0)
    {
        Graphics::IBaseObject *child = follower;
        static_cast<Graphics::IBaseObject *>(attachedTo)->RemoveRemoteMaterial(child);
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
    *total += 0x30;
}

GraphicsStructures::NodeAttachDependency *CreateNodeAttachDependencyForVtable();

void GraphicsStructures::Dependency::OnAttached()
{
}

void GraphicsStructures::Dependency::OnDetached()
{
}

// From src/Core/0x00568D30_Math_Vector4f_AddHomogeneous.cpp
// FUNCTION: 0x00568D30
Math::Vector4f *Math::Vector4f::AddHomogeneous(const Vector4f *other)
{
    Math::Vector4f tmp(other->x, other->y, other->z, other->w);
    this->NormalizeW();
    tmp.NormalizeW();
    float keepW = this->w;
    _mm_store_ps((float *)this, _mm_add_ps(_mm_load_ps((float *)this), _mm_load_ps(&tmp.x)));
    this->w = keepW;
    return this;
}

// From src/Rendering/0x00568D90_GraphicsStructures_Dependency_Detach.cpp
// FUNCTION: 0x00568D90
void GraphicsStructures::Dependency::Detach()
{
    if (this->target != 0)
    {
        this->target->RemoveDependent(this);
    }
    this->Clear();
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
    __declspec(align(16)) Math::Float4 pos;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    pos.w = 1.0f;
    __declspec(align(16)) Quaternion rot(0.0f, 0.0f, 0.0f, 1.0f);
    bool r = targetNode->EnsureTransformsUpdated();
    targetNode->GetWorldTranslation(&pos.x);
    targetNode->GetWorldRotation(&rot.x);
    if (Math::VectorUA4f::NotEqualsHomogeneous(&offsetTranslation, (void *)Math::Vector4f::UnitW()))
    {
        __declspec(align(16)) Math::Float4 out;
        if (Math::VectorUA4f::NotEquals4(&rot.x, (float *)Math::VectorUA4f::UnitW()))
        {
            reinterpret_cast<Math::Vector4f &>(pos).AddHomogeneous((const Math::Vector4f *)Quaternion::RotateVector4(
                &out, &rot, reinterpret_cast<const Math::Float4 *>(offsetTranslation)));
        }
        else
        {
            reinterpret_cast<Math::Vector4f &>(pos).AddHomogeneous((const Math::Vector4f *)&offsetTranslation);
        }
    }
    if (Math::VectorUA4f::NotEquals4(offsetRotation, (float *)Math::VectorUA4f::UnitW()))
    {
        Quaternion product;
        rot = *Quaternion::Multiply(&product, rot, reinterpret_cast<const Quaternion &>(offsetRotation));
    }
    follower->SetPlace(reinterpret_cast<const Math::Vector4f *>(&pos));
    follower->SetOrientation(&rot);
    return r;
}

// FUNCTION: 0x00568EF0
void GraphicsStructures::ObjectAttachDependency::SetTarget(void *target)
{
    this->target = static_cast<Object *>(target);
    if (target != 0)
    {
        follower->SetCrustFollowedObject(target);
        ObjectNode *node = this->target->FindNodeByName(&targetNodeName);
        if (node != 0)
        {
            targetNode = node;
        }
    }
}
