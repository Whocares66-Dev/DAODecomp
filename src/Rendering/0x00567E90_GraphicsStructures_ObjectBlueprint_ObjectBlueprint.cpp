#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"

// FUNCTION: 0x00567E90
GraphicsStructures::ObjectBlueprint::~ObjectBlueprint()
{
    delete rootNodeBlueprint;
}
