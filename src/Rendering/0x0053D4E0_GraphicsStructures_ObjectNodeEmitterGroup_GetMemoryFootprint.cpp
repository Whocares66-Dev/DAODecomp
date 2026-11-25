#include "GraphicsStructures/ObjectNodeEmitterGroup.h"
#include "GraphicsStructures/Object.h"

// FUNCTION: 0x0053D4E0
void GraphicsStructures::ObjectNodeEmitterGroup::GetMemoryFootprint(int* bytes, int* extra)
{
    int* b = bytes;
    int* e = extra;
    *b = 0;
    *e = 0;
    *b += 0x250;
    ObjectNode::GetMemoryFootprint((int*)&bytes, (int*)&extra);
    *b += (int)bytes;
    *e += (int)extra;
}
