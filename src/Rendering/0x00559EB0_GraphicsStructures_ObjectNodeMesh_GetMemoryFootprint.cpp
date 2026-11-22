#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

}

namespace GraphicsStructures {
class ObjectNodeMesh : public ObjectNode {
public:
    virtual void GetMemoryFootprint(int *a, int *b);
};
}

// FUNCTION: 0x00559EB0
void GraphicsStructures::ObjectNodeMesh::GetMemoryFootprint(int *a, int *b)
{
    int *pa = a;
    int *pb = b;
    *pa = 0;
    *pb = 0;
    *pa += 0x1d0;
    ObjectNode::GetMemoryFootprint((int *)&a, (int *)&b);
    *pa += (int)a;
    *pb += (int)b;
}
