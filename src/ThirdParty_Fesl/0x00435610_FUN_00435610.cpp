// Candidate for 0x00596820 GraphicsStructures::ModelHierarchyReader::FinishOwnBlueprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ModelHierarchyReader {
public:
    int pad0[9];  // 0x00-0x23, unused by this function
    bool FinishBlueprint(void* modelBlueprint);
    bool FinishOwnBlueprint();
};
}

// FUNCTION: 0x00435610
bool GraphicsStructures::ModelHierarchyReader::FinishOwnBlueprint()
{
    return FinishBlueprint((char*)this + 0x4c0);
}
