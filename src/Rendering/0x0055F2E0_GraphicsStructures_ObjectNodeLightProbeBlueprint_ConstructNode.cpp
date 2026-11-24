#include <new>
#include "GraphicsStructures/ObjectNodeLightProbe.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0055F2E0
void* __cdecl GraphicsStructures::ObjectNodeLightProbeBlueprint::ConstructNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodeLightProbe((Object*)owner, (ObjectNodeBlueprint*)blueprint);
}
