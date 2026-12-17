// The original translation unit of the object 0x005B0A90..0x005B0B80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitterTarget.h"
#include "GraphicsStructures/Dependency.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "Math/VectorUA4f.h"
#include <new>
#include "GUI/HeadPreset.h"
#include "Graphics/Batch.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "Math/Matrix4x4f.h"
#include "Physics/RigidBodyPrototype.h"
#include "Quaternion.h"
#include "GraphicsStructures/ModelExport.h"
#include "GraphicsStructures/ExportValue.h"

// FUNCTION: 0x005B0A90
unsigned GraphicsStructures::ObjectNodeEmitterTargetBlueprint::GetNodeSize()
{
    return 400;
}

// FUNCTION: 0x005B0AA0
void GraphicsStructures::ObjectNodeEmitterTargetBlueprint::GetMemoryFootprint(int *bytes, int *extra)
{
    int baseBytes, baseExtra;
    *bytes = 0;
    *extra = 0;
    *bytes += 0x190;
    ObjectNodeBlueprint::GetMemoryFootprint(&baseBytes, &baseExtra);
    *bytes += baseBytes;
    *extra += baseExtra;
}

// FUNCTION: 0x005B0AE0
GraphicsStructures::ObjectNodeEmitterTarget *GraphicsStructures::ObjectNodeEmitterTarget::Create(
    void *mem, Object *owner, ObjectNodeBlueprint *blueprint)
{
    return new (mem) ObjectNodeEmitterTarget(owner, blueprint);
}

// FUNCTION: 0x005B0B80
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeEmitterTargetBlueprint::Instantiate(
    char **cursor, unsigned int *auxiliary, Object *owner, Object *target, ObjectBlueprint *blueprint,
    Graphics::GraphicsDriver *driver)
{
    ObjectNodeEmitterTarget *node = ObjectNodeEmitterTarget::Create(*cursor, owner, this);
    *cursor += sizeof(*node);
    InitNode(owner, auxiliary, node, driver);
    node->instantiated = true;
    owner->SetForceUpdate(true);
    unsigned int count = children.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        ObjectNode *child = children[i]->Instantiate(cursor, auxiliary, owner, target, blueprint, driver);
        if (child != 0)
            node->AddChild(child);
    }
    return node;
}

// Overrides with the same code as a sibling class's (the linker folded each pair).
namespace GraphicsStructures
{
using namespace Graphics;
void GraphicsStructures::ObjectNodeEmitterTarget::GetMemoryFootprint(int *bytes, int *extra)
{
    int baseFirst;
    int baseSecond;
    *bytes = 0;
    *extra = 0;
    *bytes += sizeof(ObjectNodeEmitterTarget);
    ObjectNode::GetMemoryFootprint(&baseFirst, &baseSecond);
    *bytes += baseFirst;
    *extra += baseSecond;
}

} // namespace GraphicsStructures
// the exe folds this trivial body with bytes b812000000c3 (0x009C89F0)
int GraphicsStructures::ObjectNodeEmitterTarget::GetKind()
{
    return 18;
}
