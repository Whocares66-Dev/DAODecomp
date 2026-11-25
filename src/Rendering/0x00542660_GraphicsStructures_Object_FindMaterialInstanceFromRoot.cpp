#include "GraphicsStructures/Object.h"

// FUNCTION: 0x00542660
void GraphicsStructures::Object::FindMaterialInstanceFromRoot(void* argument)
{
    FindMaterialInstanceByNodeName(rootNode, *static_cast<const ECBase::ECString*>(argument));
}