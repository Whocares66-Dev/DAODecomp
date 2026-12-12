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
void GraphicsStructures::ObjectNodeEmitterTarget::UpdateWorldTransform(Math::Matrix4x4f *a, Math::Matrix4x4f *b,
                                                                       Math::Matrix4x4f *c)
{
    Math::Matrix4x4f inv;
    Math::Matrix4x4f prod;
    if (followDependency != 0)
    {
        followDependency->Update();
        Math::Vector4f sc;
        float s = owner->GetScale();
        sc.x = s;
        sc.y = s;
        sc.z = s;
        UpdateChildren(children.size(), &sc, &inv, &prod);
    }
    else
    {
        ObjectNode::UpdateWorldTransform(a, b, c);
    }
}
