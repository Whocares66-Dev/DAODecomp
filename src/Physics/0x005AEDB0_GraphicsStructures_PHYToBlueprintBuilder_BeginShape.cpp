// Candidate for 0x005AEDB0 GraphicsStructures::PHYToBlueprintBuilder::BeginShape. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void BeginShape();
private:
    char pad0[0x24];
    int unk24;
};
}

// FUNCTION: 0x005AEDB0
void GraphicsStructures::PHYToBlueprintBuilder::BeginShape()
{
    unk24 = -1;
}
