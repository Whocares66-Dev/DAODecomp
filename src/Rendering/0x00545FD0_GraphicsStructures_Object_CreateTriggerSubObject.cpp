#include "GraphicsStructures/TriggerSubObject.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {



class Object {
public:
    void CreateTriggerSubObject(const void* points, const void* triangleCorners, unsigned int pointCount, unsigned int cornerCount);
private:
    int pad0[0x248 / 4];
    TriggerSubObject* triggerSubObject;
};

}

// FUNCTION: 0x00545FD0
void GraphicsStructures::Object::CreateTriggerSubObject(const void* points, const void* triangleCorners, unsigned int pointCount, unsigned int cornerCount)
{
    triggerSubObject = new TriggerSubObject(points, triangleCorners, pointCount, cornerCount);
}
