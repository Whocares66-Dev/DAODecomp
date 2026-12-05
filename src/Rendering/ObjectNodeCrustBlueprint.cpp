// The original translation unit of the object 0x005B2F80..0x005B3260 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeCrustBlueprint.h"
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/CrustHookMap.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/Dependency.h"
#include "Math/Matrix4x4f.h"

class AttachDependency
{
  public:
    virtual ~AttachDependency()
    {
    }
};

namespace GraphicsStructures
{
class AttachDependency
{
  public:
    virtual ~AttachDependency();
};

} // namespace GraphicsStructures

// From
// src/Rendering/0x0057B820_GraphicsStructures_ObjectNodeCrust_ObjectNodeCrust.cpp

// FUNCTION: 0x005B2F80
int GraphicsStructures::ObjectNodeCrustBlueprint::GetTreeSize(int targetAddress)
{
    Object *target = reinterpret_cast<Object *>(targetAddress);
    if (target && target->crustMap)
    {
        const unsigned hookCount = target->crustMap->GetNodeCount(hookId);
        const unsigned treeSize = ObjectNodeBlueprint::GetTreeSize(0);
        const unsigned hookBytes = treeSize * hookCount;
        unsigned nodeSize;
        // VC8 merges the two virtual calls after allocating the hook count to EDI.
        if (hookCount)
            nodeSize = GetNodeSize();
        else
            nodeSize = GetNodeSize();
        return hookBytes + nodeSize;
    }
    return ObjectNodeBlueprint::GetTreeSize(0);
}

// FUNCTION: 0x005B2FE0
void GraphicsStructures::ObjectNodeCrustBlueprint::GetMemoryFootprint(int *size, int *extra)
{
    int *piVar1 = size;
    int *piVar2 = extra;
    int **pa = &size;
    int **pb = &extra;
    *piVar1 = 0;
    *piVar2 = 0;
    *piVar1 += 0x140;
    ObjectNodeBlueprint::GetMemoryFootprint((int *)pa, (int *)pb);
    *piVar1 += (int)size;
    *piVar2 += (int)extra;
}

// From
// src/Rendering/0x005B3020_GraphicsStructures_ObjectNodeCrust_ObjectNodeCrust.cpp
// FUNCTION: 0x005B3020
void *__cdecl GraphicsStructures::ObjectNodeCrust::Create(void *memory, void *a, void *b)
{
    return new (memory) GraphicsStructures::ObjectNodeCrust((Object *)a, (ObjectNodeBlueprint *)b);
}

// From
// src/Rendering/0x005B3080_GraphicsStructures_ObjectNodeCrustBlueprint_Instantiate.cpp
// FUNCTION: 0x005B3080
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeCrustBlueprint::Instantiate(
    char **cursor, void *auxiliary, Object *owner, Object *target, ObjectBlueprint *objectBlueprint, int *readerWord)
{
    if (target != 0)
    {
        unsigned int count = 0;
        ObjectNodeCrust *node = 0;
        CrustHookMap *map = target->crustMap;
        if (map != 0)
        {
            count = map->GetNodeCount(hookId);
            node = static_cast<ObjectNodeCrust *>(ObjectNodeCrust::Create(*cursor, owner, this));
            *cursor += sizeof(ObjectNodeCrust);
            InitNode(owner, auxiliary, node, readerWord);
            node->hookId = -1;
        }

        for (unsigned int i = 0; i < count; ++i)
        {
            node->AddChild(InstantiateHook((void **)cursor, auxiliary, owner, target, objectBlueprint, readerWord));
        }
        if (count > 0)
        {
            owner->flag279 = 1;
        }
        return node;
    }
    return InstantiateHook((void **)cursor, auxiliary, owner, target, objectBlueprint, readerWord);
}

// From
// src/Rendering/0x005B3180_GraphicsStructures_ObjectNodeCrustBlueprint_InstantiateHook.cpp
// FUNCTION: 0x005B3180
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeCrustBlueprint::InstantiateHook(void **cursor, void *a2,
                                                                                              Object *owner,
                                                                                              Object *target, void *a5,
                                                                                              void *a6)
{
    ObjectNodeCrust *node = static_cast<ObjectNodeCrust *>(ObjectNodeCrust::Create(*cursor, owner, this));
    *cursor = static_cast<char *>(*cursor) + sizeof(ObjectNodeCrust);
    node->hookId = hookId;
    InitNode(owner, a2, node, a6);

    const unsigned childCount = children.size();
    for (unsigned i = 0; i < childCount; ++i)
    {
        ObjectNode *child =
            children[i]->Instantiate((char **)cursor, a2, owner, target, (ObjectBlueprint *)a5, (int *)a6);
        if (child)
        {
            node->AddChild(child);
        }
    }

    owner->AddCrustNode(node);
    return node;
}

// the exe folds this trivial body with bytes b890010000c3 (0x005B0A90)
unsigned int GraphicsStructures::ObjectNodeCrustBlueprint::GetNodeSize()
{
    return 400;
}
