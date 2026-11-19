// Candidate for 0x0057CEB0 GraphicsStructures::ObjectNodeMeshBlueprint::GetNodeSize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ObjectNodeMeshBlueprint {
public:
    int pad0[0x1ac / 4];
    unsigned char unk1AC;
    int GetNodeSize();
};
}

// FUNCTION: 0x0057CEB0
int GraphicsStructures::ObjectNodeMeshBlueprint::GetNodeSize()
{
    return ((unk1AC != 0 ? -1 : 0) & 0x10) + 0x1d0;
}
