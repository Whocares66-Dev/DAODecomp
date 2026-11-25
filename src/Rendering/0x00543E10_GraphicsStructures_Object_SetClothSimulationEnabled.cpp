#include "GraphicsStructures/Object.h"

// FUNCTION: 0x00543E10
void GraphicsStructures::Object::SetClothSimulationEnabled(bool enabled)
{
    SetClothSimulationInTree(enabled, rootNode);
}
