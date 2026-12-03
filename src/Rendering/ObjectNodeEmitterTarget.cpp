#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterTarget.h"
#include "GraphicsStructures/Dependency.h" // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();

// From
// src/Rendering/0x00568F20_GraphicsStructures_ObjectNodeEmitterTarget_SetFollowObject.cpp
// FUNCTION: 0x00568F20
void GraphicsStructures::ObjectNodeEmitterTarget::SetFollowObject(Dependency *target)
{
    followDependency = target;
}

// From
// src/Rendering/0x00568F30_GraphicsStructures_ObjectNodeEmitterTarget_ClearAttachDependency.cpp
// FUNCTION: 0x00568F30
void GraphicsStructures::ObjectNodeEmitterTarget::ClearAttachDependency()
{
    followDependency = 0;
}

// From
// src/Rendering/0x00568F40_GraphicsStructures_ObjectNodeEmitterTarget_DeleteAttachDependency.cpp
// FUNCTION: 0x00568F40
void GraphicsStructures::ObjectNodeEmitterTarget::DeleteAttachDependency()
{
    if (followDependency)
    {
        delete followDependency;
        followDependency = 0;
    }
}

// From
// src/Rendering/0x00568F70_GraphicsStructures_ObjectNodeEmitterTarget_UpdateWorldTransform.cpp
// FUNCTION: 0x00568F70
void GraphicsStructures::ObjectNodeEmitterTarget::UpdateWorldTransform(void *a, void *b, void *c)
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

// From
// src/Rendering/0x005B0AE0_GraphicsStructures_ObjectNodeEmitterTarget_ObjectNodeEmitterTarget.cpp
// FUNCTION: 0x005B0AE0
void *__cdecl GraphicsStructures::ObjectNodeEmitterTarget::CreateObjectNodeEmitterTarget(void *mem, void *owner,
                                                                                         void *blueprint)
{
    return new (mem) GraphicsStructures::ObjectNodeEmitterTarget(owner, blueprint);
}

// FUNCTION: 0x005B0B80
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeEmitterTargetBlueprint::Instantiate(
    char **cursor, void *auxiliary, Object *owner, Object *target, ObjectBlueprint *blueprint, int *readerWord)
{
    ObjectNodeEmitterTarget *node = static_cast<ObjectNodeEmitterTarget *>(
        ObjectNodeEmitterTarget::CreateObjectNodeEmitterTarget(*cursor, owner, this));
    *cursor += sizeof(*node);
    InitNode(owner, auxiliary, node, readerWord);
    node->instantiated = true;
    owner->SetForceUpdate(true);
    unsigned int count = children.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        ObjectNode *child =
            (*children.GetOrDefault(i))->Instantiate(cursor, auxiliary, owner, target, blueprint, readerWord);
        if (child != 0)
            node->AddChild(child);
    }
    return node;
}

// Overrides with the same code as a sibling class's (the linker folded each pair).
namespace GraphicsStructures
{
using namespace Graphics;
void GraphicsStructures::ObjectNodeEmitterTarget::GetMemoryFootprint(int *a, int *b)
{
    int *pa = a;
    int *pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x190;
    ObjectNode::GetMemoryFootprint((int *)&a, (int *)&b);
    *pa += (int)a;
    *pb += (int)b;
}

} // namespace GraphicsStructures
// the exe folds this trivial body with bytes b812000000c3 (0x009C89F0)
int GraphicsStructures::ObjectNodeEmitterTarget::GetKind()
{
    return 18;
}
