#include "GraphicsStructures/ObjectNodeBlueprint.h"
namespace GraphicsStructures {


class ObjectNodeEmitterGroupBlueprint : public ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeEmitterGroupBlueprint();
    void GetMemoryFootprint(int* size, int* extra);
};
}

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
