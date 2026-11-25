// Candidate for 0x005B0AA0 GraphicsStructures::ObjectNodeEmitterTargetBlueprint::GetMemoryFootprint.

#include "GraphicsStructures/ObjectNodeEmitterTargetBlueprint.h"


// FUNCTION: 0x005B0AA0
void GraphicsStructures::ObjectNodeEmitterTargetBlueprint::GetMemoryFootprint(int* a, int* b)
{
    int* pa = a;
    int* pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x190;
    ObjectNodeBlueprint::GetMemoryFootprint((int*)&a, (int*)&b);
    *pa += (int)a;
    *pb += (int)b;
}
