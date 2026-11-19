// Candidate for 0x0052E150 GraphicsStructures::SpeedTreeInstance::FindSimulatableNodeByName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    int pad0[0x3A];
    void* simulatableNode;
    void* FindSimulatableNodeByName(void* unused);
};
}

// FUNCTION: 0x0052E150
void* GraphicsStructures::SpeedTreeInstance::FindSimulatableNodeByName(void* unused)
{
    return simulatableNode;
}
