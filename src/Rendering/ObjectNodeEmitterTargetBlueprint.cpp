// The original translation unit of the object 0x005B0A90..0x005B0B80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitterTarget.h"
#include "GraphicsStructures/Dependency.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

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
void GraphicsStructures::ObjectNodeEmitterTargetBlueprint::GetMemoryFootprint(int *a, int *b)
{
    int &main = *a;
    int &other = *b;
    int baseMain, baseOther;
    main = 0;
    other = 0;
    main += 0x190;
    ObjectNodeBlueprint::GetMemoryFootprint(&baseMain, &baseOther);
    main += baseMain;
    other += baseOther;
}

// From
// src/Rendering/0x005B0AE0_GraphicsStructures_ObjectNodeEmitterTarget_ObjectNodeEmitterTarget.cpp
// FUNCTION: 0x005B0AE0
void *__cdecl GraphicsStructures::ObjectNodeEmitterTarget::Create(void *mem, void *owner, void *blueprint)
{
    return new (mem) GraphicsStructures::ObjectNodeEmitterTarget(owner, blueprint);
}
