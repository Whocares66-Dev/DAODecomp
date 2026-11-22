#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

class ResourceVisitable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Visit(void* visitor);
};

class ObjectNodeCloth {
public:
    void CollectResourceFootprint(void* visitor);
private:
    int pad0[0x488 / 4];
    ResourceVisitable* vertexBuffer;
    ResourceVisitable* indexBuffer;
};

}

// FUNCTION: 0x00563F80
void GraphicsStructures::ObjectNodeCloth::CollectResourceFootprint(void* visitor)
{
    int* v = reinterpret_cast<int*>(visitor);
    int saved = v[0x24 / 4];
    v[0x24 / 4] = 0x10;
    reinterpret_cast<ObjectNode*>(this)->ObjectNode::CollectResourceFootprint(visitor);
    if (vertexBuffer != 0) {
        vertexBuffer->Visit(visitor);
    }
    if (indexBuffer != 0) {
        indexBuffer->Visit(visitor);
    }
    v[0x24 / 4] = saved;
}
