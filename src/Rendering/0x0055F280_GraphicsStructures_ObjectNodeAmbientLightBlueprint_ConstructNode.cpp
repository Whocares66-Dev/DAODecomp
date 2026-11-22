#include <new>
#include "GraphicsStructures/ObjectNodeAmbientLight.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

class ObjectNodeAmbientLightBlueprint {
public:
    static void* ConstructNode(void* memory, void* owner, void* blueprint);
};

}

// FUNCTION: 0x0055F280
void* __cdecl GraphicsStructures::ObjectNodeAmbientLightBlueprint::ConstructNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) ObjectNodeAmbientLight(owner, blueprint);
}
