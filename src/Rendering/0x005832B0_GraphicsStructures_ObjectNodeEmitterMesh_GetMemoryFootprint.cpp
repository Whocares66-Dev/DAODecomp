#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {
class MeshParticle {
};

template<class T> class ObjectNodeEmitterMesh {
public:
    void GetMemoryFootprint(unsigned int* a, unsigned int* b);
private:
    char pad0[0x570];
};
}

// FUNCTION: 0x005832B0
void GraphicsStructures::ObjectNodeEmitterMesh<GraphicsStructures::MeshParticle>::GetMemoryFootprint(unsigned int* a, unsigned int* b)
{
    unsigned int* pa = a;
    unsigned int* pb = b;
    *pa = 0;
    *pb = 0;
    *pa = *pa + 0x570;
    reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this) - 0xC)->ObjectNode::GetMemoryFootprint((int*)&a, (int*)&b);
    *pa = *pa + (unsigned int)a;
    *pb = *pb + (unsigned int)b;
}
