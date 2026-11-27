#include "GraphicsStructures/ObjectNodeEmitterGroupBlueprint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterGroup.h"
#include <new>

// FUNCTION: 0x005B3340
void GraphicsStructures::ObjectNodeEmitterGroupBlueprint::GetMemoryFootprint(int* size, int* extra)
{
    int a;
    int b;
    *size = 0;
    *extra = 0;
    *size += 0x150;
    ObjectNodeBlueprint::GetMemoryFootprint(&a, &b);
    *size += a;
    *extra += b;
}

// FUNCTION: 0x005B3380
void* __cdecl GraphicsStructures::ObjectNodeEmitterGroupBlueprint::ConstructNode(void* memory, void* a, void* b)
{
    return new (memory) ObjectNodeEmitterGroup((GraphicsStructures::Object *)(a), (GraphicsStructures::ObjectNodeBlueprint *)(b));
}
