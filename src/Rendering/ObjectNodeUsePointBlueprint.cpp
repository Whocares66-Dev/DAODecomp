// The original translation unit of the object 0x005B0580..0x005B0650 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/ObjectNodeUsePointBlueprint.h"
#include "GraphicsStructures/ObjectNodeSnaptoPointBlueprint.h"
#include "GraphicsStructures/ObjectNodeUsePoint.h"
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

// From src/Rendering/0x005657D0_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x005657D0
void GraphicsStructures::ExportValue::Set(float *source)
{
    target = source;
    value = *source;
}

// From src/Rendering/0x00565A50_GraphicsStructures_ExportValue_ExportValue.cpp
// FUNCTION: 0x00565A50
void GraphicsStructures::ExportValue::Init(const float *source)
{
    target = (float *)source;
    x = source[0];
    y = source[1];
    z = source[2];
    w = source[3];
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
