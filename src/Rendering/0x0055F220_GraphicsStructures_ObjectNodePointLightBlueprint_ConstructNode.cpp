#include "GraphicsStructures/ObjectNodePointLight.h"  // verified class header (tools/adopt.py)
#include <new>

// FUNCTION: 0x0055F220
void* __cdecl GraphicsStructures::ObjectNodePointLightBlueprint::ConstructNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodePointLight((Object*)owner, (ObjectNodeBlueprint*)blueprint);
}
