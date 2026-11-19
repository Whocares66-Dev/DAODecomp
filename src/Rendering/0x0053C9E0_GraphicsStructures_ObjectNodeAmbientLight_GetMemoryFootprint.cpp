// Candidate for 0x0053C9E0 GraphicsStructures::ObjectNodeAmbientLight::GetMemoryFootprint. Check: python tools/daocheck.py <this file>

namespace GraphicsStructures {
class ObjectNode {
public:
    void GetMemoryFootprint(int *a, int *b);
};

class ObjectNodeAmbientLight {
public:
    void GetMemoryFootprint(unsigned int *nodeBytes, unsigned int *otherBytes);
};
}

// FUNCTION: 0x0053C9E0
void GraphicsStructures::ObjectNodeAmbientLight::GetMemoryFootprint(unsigned int *nodeBytes, unsigned int *otherBytes)
{
    unsigned int *puVar1 = nodeBytes;
    unsigned int *puVar2 = otherBytes;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 = *puVar1 + 0x1b0;
    ((GraphicsStructures::ObjectNode *)this)->GetMemoryFootprint((int *)&nodeBytes, (int *)&otherBytes);
    *puVar1 = *puVar1 + (unsigned int)nodeBytes;
    *puVar2 = *puVar2 + (unsigned int)otherBytes;
}
