#include <new>
#include "GraphicsStructures/ObjectNodeAmbientLight.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x0055F280
void* __cdecl GraphicsStructures::ObjectNodeAmbientLightBlueprint::ConstructNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodeAmbientLight((Object*)owner, (ObjectNodeBlueprint*)blueprint);
}
