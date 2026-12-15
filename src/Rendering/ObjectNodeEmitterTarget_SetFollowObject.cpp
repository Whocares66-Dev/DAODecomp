// The original translation unit of the object 0x00568F20..0x00569090 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeEmitterTarget.h"
#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/Object.h"
#include "Math/Matrix4x4f.h"
#include "Math/Vector4f.h"

// FUNCTION: 0x00568F20
void GraphicsStructures::ObjectNodeEmitterTarget::SetFollowObject(Dependency *target)
{
    followDependency = target;
}

// FUNCTION: 0x00568F30
void GraphicsStructures::ObjectNodeEmitterTarget::ClearAttachDependency()
{
    followDependency = 0;
}

// FUNCTION: 0x00568F40
void GraphicsStructures::ObjectNodeEmitterTarget::DeleteAttachDependency()
{
    if (followDependency)
    {
        delete followDependency;
        followDependency = 0;
    }
}

// FUNCTION: 0x00568F70
void GraphicsStructures::ObjectNodeEmitterTarget::UpdateWorldTransform(Math::Matrix4x4f *parentWorld,
                                                                       Math::Matrix4x4f *objectWorld,
                                                                       Math::Matrix4x4f *inverseObjectWorld)
{
    Math::Matrix4x4f inverse;
    Math::Matrix4x4f product;
    if (followDependency != 0)
    {
        followDependency->Update();
        Math::Vector4f scale;
        float ownerScale = owner->GetScale();
        scale.x = ownerScale;
        scale.y = ownerScale;
        scale.z = ownerScale;
        unsigned count = children.size();
        for (unsigned i = 0; i < count; i++)
        {
            children[i]->UpdateWorldTransform(
                &worldMatrix, &objectWorldMatrix,
                Math::Matrix4x4f::Multiply(&product, &modelSpaceMatrix, worldMatrix.InverseScaled(&inverse, scale)));
        }
    }
    else
    {
        ObjectNode::UpdateWorldTransform(parentWorld, objectWorld, inverseObjectWorld);
    }
}
