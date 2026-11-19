// Candidate for 0x00568D10 GraphicsStructures::NodeAttachDependency::GetMemoryFootprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class NodeAttachDependency {
public:
    void GetMemoryFootprint(unsigned int* total, unsigned int* other);
};
}

// FUNCTION: 0x00568D10
void GraphicsStructures::NodeAttachDependency::GetMemoryFootprint(unsigned int* total, unsigned int* other)
{
    *total = 0;
    *other = 0;
    *total += 0x30;
}
