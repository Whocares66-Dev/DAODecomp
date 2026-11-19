// Candidate for 0x0057B940 GraphicsStructures::ObjectNodeCrust::SetAttachDependency. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ObjectNodeCrust {
public:
    char pad0[0x184];
    void* unk184;
    void SetAttachDependency(void* dependency);
};
}

// FUNCTION: 0x0057B940
void GraphicsStructures::ObjectNodeCrust::SetAttachDependency(void* dependency)
{
    unk184 = dependency;
}
