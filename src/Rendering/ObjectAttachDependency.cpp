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
extern unsigned int DAT_00C1EF00;
extern Math::Vector4f DAT_00C1EEF0;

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
