#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/Object.h"

#include <string.h>

// FUNCTION: 0x00542EA0
void GraphicsStructures::ObjectAttachDependency::SetOffsetTranslation(const Math::VectorUA4f *translation)
{
    if (static_cast<const void *>(offsetTranslation) != translation)
    {
        memcpy(offsetTranslation, translation, sizeof(offsetTranslation));
    }
}

// FUNCTION: 0x00542ED0
void GraphicsStructures::ObjectAttachDependency::SetOffsetRotation(Math::VectorUA4f rotation)
{
    offsetRotation[0] = rotation.x;
    offsetRotation[1] = rotation.y;
    offsetRotation[2] = rotation.z;
    offsetRotation[3] = rotation.w;
}

// Emit the vftable and its deleting destructor for verification.
// FUNCTION: 0x00542EF0 GraphicsStructures::ObjectAttachDependency::`scalar deleting destructor'
void DestroyObjectAttachDependencyForVtable(GraphicsStructures::ObjectAttachDependency *dependency)
{
    dependency->GraphicsStructures::ObjectAttachDependency::~ObjectAttachDependency();
}

// FUNCTION: 0x0054A3E0
void GraphicsStructures::ObjectAttachDependency::RemoveFromFollower()
{
    if (follower != 0)
    {
        follower->RemoveDependency(this);
    }
}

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

#include "Math/Vector4f.h"

// These references share the guard and vector used by Math::Vector4f::UnitW().
// Math::Vector4f::UnitW's guarded (0, 0, 0, 1) as this unit builds it inline (guard 0x00C1EF00).
unsigned int DAT_00C1EF00;
Math::Vector4f DAT_00C1EEF0;

static __forceinline const Math::Vector4f &AttachmentUnitW()
{
    if (!(DAT_00C1EF00 & 1))
    {
        DAT_00C1EF00 |= 1;
        DAT_00C1EEF0.x = 0.0f;
        DAT_00C1EEF0.y = 0.0f;
        DAT_00C1EEF0.z = 0.0f;
        DAT_00C1EEF0.w = 1.0f;
    }
    return DAT_00C1EEF0;
}

// From src/Rendering/0x00542DD0_GraphicsStructures_ObjectAttachDependency_ObjectAttachDependency.cpp
// FUNCTION: 0x00542DD0
GraphicsStructures::ObjectAttachDependency::ObjectAttachDependency(Object *childObject)
{
    follower = childObject;
    const Math::Vector4f &t = AttachmentUnitW();
    offsetTranslation[0] = t.x;
    offsetTranslation[1] = t.y;
    offsetTranslation[2] = t.z;
    offsetTranslation[3] = t.w;
    const Math::VectorUA4f *p = Math::VectorUA4f::UnitW();
    offsetRotation[0] = p->x;
    offsetRotation[1] = p->y;
    offsetRotation[2] = p->z;
    offsetRotation[3] = p->w;
}

#include "GraphicsStructures/ObjectNode.h"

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
