// Candidate for 0x0057B960 GraphicsStructures::ObjectNodeCrust::ClearAttachDependency. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ObjectNodeCrust {
public:
    char pad0[0x184];
    void* unk184;
    void ClearAttachDependency();
};
}

// FUNCTION: 0x0057B960
void GraphicsStructures::ObjectNodeCrust::ClearAttachDependency()
{
    unk184 = 0;
}
