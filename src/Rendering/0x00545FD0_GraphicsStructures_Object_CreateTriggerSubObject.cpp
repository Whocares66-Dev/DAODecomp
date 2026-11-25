#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/TriggerSubObject.h"

// FUNCTION: 0x00545FD0
void GraphicsStructures::Object::CreateTriggerSubObject(const void* points, const void* triangleCorners, unsigned int pointCount, unsigned int cornerCount)
{
    triggerSubObject = new TriggerSubObject(points, triangleCorners, pointCount, cornerCount);
}