// Candidate for 0x005B5CC0 GraphicsStructures::ObjectNodeUsePoint::GetMemoryFootprint.

namespace GraphicsStructures {
class ObjectNode {
public:
    void GetMemoryFootprint(int* a, int* b);
};

class ObjectNodeUsePoint : public ObjectNode {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
};
}

// FUNCTION: 0x005B5CC0
void GraphicsStructures::ObjectNodeUsePoint::GetMemoryFootprint(unsigned int* size, unsigned int* shared)
{
    unsigned int* puVar1 = size;
    unsigned int* puVar2 = shared;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 += 0x180;
    ObjectNode::GetMemoryFootprint((int*)&size, (int*)&shared);
    *puVar1 += *(unsigned int*)&size;
    *puVar2 += *(unsigned int*)&shared;
}
