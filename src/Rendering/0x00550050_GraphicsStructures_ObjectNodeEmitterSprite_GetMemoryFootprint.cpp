#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {

class ObjectNodeLinked : public ObjectNode {
public:
    void GetMemoryFootprint(int* a, int* b);
};

}

// FUNCTION: 0x00550050
void GraphicsStructures::ObjectNodeLinked::GetMemoryFootprint(int* a, int* b)
{
    int* pb = b;
    int* pa = a;
    *pa = 0;
    *pb = 0;
    *pa = *pa + 0x520;
    ObjectNode::GetMemoryFootprint((int*)&a, (int*)&b);
    *pa = *pa + (unsigned int)a;
    *pb = *pb + (unsigned int)b;
}
