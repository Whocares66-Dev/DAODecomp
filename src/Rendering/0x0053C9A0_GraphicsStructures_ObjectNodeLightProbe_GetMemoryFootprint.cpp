// Candidate for 0x0053C9A0 GraphicsStructures::ObjectNodeLightProbe::GetMemoryFootprint. Check: python tools/daocheck.py <this file>

namespace GraphicsStructures {
class ObjectNode {
public:
    void GetMemoryFootprint(int *a, int *b);
};

class ObjectNodeLightProbe {
public:
    void GetMemoryFootprint(unsigned int *nodeBytes, unsigned int *otherBytes);
};
}

// FUNCTION: 0x0053C9A0
void GraphicsStructures::ObjectNodeLightProbe::GetMemoryFootprint(unsigned int *nodeBytes, unsigned int *otherBytes)
{
    unsigned int *puVar1 = nodeBytes;
    unsigned int *puVar2 = otherBytes;
    *puVar1 = 0;
    *puVar2 = 0;
    *puVar1 = *puVar1 + 0x1a0;
    ((GraphicsStructures::ObjectNode *)this)->GetMemoryFootprint((int *)&nodeBytes, (int *)&otherBytes);
    *puVar1 = *puVar1 + (unsigned int)nodeBytes;
    *puVar2 = *puVar2 + (unsigned int)otherBytes;
}
