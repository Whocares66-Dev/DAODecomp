#include "GraphicsStructures/ObjectNodePointLight.h"  // verified class header (tools/adopt.py)
#include <new>

// FUNCTION: 0x0055F220
void* __cdecl ObjectNodePointLightBlueprint_ConstructNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) GraphicsStructures::ObjectNodePointLight((GraphicsStructures::Object*)owner, (GraphicsStructures::ObjectNodeBlueprint*)blueprint);
}
