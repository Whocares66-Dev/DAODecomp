// The original translation unit of the object 0x005B0560..0x005B08E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "GraphicsStructures/ObjectNodeSnaptoPointBlueprint.h"
#include "GraphicsStructures/ObjectNodeUsePoint.h"
#include "GraphicsStructures/ObjectNodeSnaptoPoint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/Object.h"
#include "Math/VectorUA4f.h"
#include <new>
#include "GUI/HeadPreset.h"
#include "Graphics/Batch.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "Math/Matrix4x4f.h"
#include "Physics/RigidBodyPrototype.h"
#include "Quaternion.h"
#include "GraphicsStructures/ModelExport.h"
#include "GraphicsStructures/ExportValue.h"

template <> __forceinline ECBase::ECDynArray<GraphicsStructures::ObjectNodeBlueprint *>::~ECDynArray()
{
}

// FUNCTION: 0x005B0560
int GraphicsStructures::ObjectNodeUsePoint::GetKind()
{
    return 15;
}

// FUNCTION: 0x005B0580
unsigned GraphicsStructures::ObjectNodeUsePointBlueprint::GetNodeSize()
{
    return 384;
}

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x005B0590
void GraphicsStructures::ObjectNodeUsePointBlueprint::GetMemoryFootprint(int *a, int *b)
{
    int &main = *a;
    int &other = *b;
    int baseMain, baseOther;
    main = 0;
    other = 0;
    main += sizeof(ObjectNodeUsePointBlueprint);
    ObjectNodeBlueprint::GetMemoryFootprint(&baseMain, &baseOther);
    main += baseMain;
    other += baseOther;
}

// From
// src/Rendering/0x005B05D0_GraphicsStructures_ObjectNodeUsePoint_ObjectNodeUsePoint.cpp
// FUNCTION: 0x005B05D0
void *GraphicsStructures::ObjectNodeUsePoint::Create(void *where, void *owner, void *blueprint)
{
    void *result = 0;
    void *p = where;
    result = new (where) GraphicsStructures::ObjectNodeUsePoint(owner, blueprint);
    return result;
}

// From
// src/Rendering/0x005B0650_GraphicsStructures_ObjectNodeSnaptoPoint_ObjectNodeSnaptoPoint.cpp
// FUNCTION: 0x005B0650
void *GraphicsStructures::ObjectNodeSnaptoPoint::Create(void *where, void *owner, void *blueprint)
{
    void *result = 0;
    void *p = where;
    result = new (where) GraphicsStructures::ObjectNodeSnaptoPoint(owner, blueprint);
    return result;
}

// FUNCTION: 0x005B0720
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeUsePointBlueprint::Instantiate(char **arenaCursor,
                                                                                             void *a, Object *owner,
                                                                                             Object *b,
                                                                                             ObjectBlueprint *c, int *d)
{
    ObjectNode *node = static_cast<ObjectNode *>(ObjectNodeUsePoint::Create(*arenaCursor, owner, this));
    *arenaCursor += 0x180;
    InitNode(owner, a, node, d);
    node->instantiated = 1;
    unsigned count = children.size();
    unsigned i = 0;
    if (count > 0)
    {
        do
        {
            ObjectNodeBlueprint *child = children[i];
            ObjectNode *sub = child->Instantiate(arenaCursor, a, owner, b, c, d);
            if (sub != 0)
            {
                node->AddChild(sub);
            }
            ++i;
        } while (i < count);
    }
    return node;
}

// FUNCTION: 0x005B0800
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeSnaptoPointBlueprint::Instantiate(
    char **cursor, void *auxiliary, Object *owner, Object *target, ObjectBlueprint *objectBlueprint, int *readerWord)
{
    ObjectNode *node = static_cast<ObjectNode *>(ObjectNodeSnaptoPoint::Create(*cursor, owner, this));
    *cursor += sizeof(ObjectNodeSnaptoPoint);
    InitNode(owner, auxiliary, node, readerWord);
    node->instantiated = true;
    unsigned int count = children.size();
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            ObjectNodeBlueprint *blueprint = children[i];
            ObjectNode *child = blueprint->Instantiate(cursor, auxiliary, owner, target, objectBlueprint, readerWord);
            if (child != 0)
            {
                node->AddChild(child);
            }
            ++i;
        } while (i < count);
    }
    return node;
}

// Overrides with the same code as a sibling class's (the linker folded each pair).
namespace GraphicsStructures
{
using namespace Graphics;
void GraphicsStructures::ObjectNodeSnaptoPoint::GetMemoryFootprint(int *size, int *shared)
{
    int baseFirst;
    int baseSecond;
    int *puVar1 = size;
    int *puVar2 = shared;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 += 0x180;
    ObjectNode::GetMemoryFootprint(&baseFirst, &baseSecond);
    *puVar1 += baseFirst;
    *puVar2 += baseSecond;
}

} // namespace GraphicsStructures
// the exe folds this trivial body with bytes b880010000c3 (0x005B0580)
unsigned int GraphicsStructures::ObjectNodeSnaptoPointBlueprint::GetNodeSize()
{
    return 384;
}

// folded in the exe with GraphicsStructures::ObjectNodeUsePointBlueprint::GetMemoryFootprint (0x005B0590)
void GraphicsStructures::ObjectNodeSnaptoPointBlueprint::GetMemoryFootprint(int *a, int *b)
{
    int &main = *a;
    int &other = *b;
    int baseMain, baseOther;
    main = 0;
    other = 0;
    main += sizeof(ObjectNodeSnaptoPointBlueprint);
    ObjectNodeBlueprint::GetMemoryFootprint(&baseMain, &baseOther);
    main += baseMain;
    other += baseOther;
}

// Folded in the exe with GraphicsStructures::ExportValue::Init(void *) (0x00565A30).
GraphicsStructures::ExportValue::ExportValue(void *source)
{
    Init(source);
}

// Folded in the exe with GraphicsStructures::ExportValue::Init(int *) (0x00565A70).
GraphicsStructures::ExportValue::ExportValue(int *source)
{
    Init(source);
}
