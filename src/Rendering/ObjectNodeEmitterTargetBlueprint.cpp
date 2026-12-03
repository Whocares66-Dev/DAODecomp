// The original translation unit of the object 0x005B0A90..0x005B0B80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitterTarget.h"
#include "GraphicsStructures/Dependency.h" // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x005B0A90
unsigned GraphicsStructures::ObjectNodeEmitterTargetBlueprint::GetNodeSize()
{
    return 400;
}

// From
// src/Rendering/0x005B0AE0_GraphicsStructures_ObjectNodeEmitterTarget_ObjectNodeEmitterTarget.cpp
// FUNCTION: 0x005B0AE0
void *__cdecl GraphicsStructures::ObjectNodeEmitterTarget::Create(void *mem, void *owner,
                                                                                         void *blueprint)
{
    return new (mem) GraphicsStructures::ObjectNodeEmitterTarget(owner, blueprint);
}
