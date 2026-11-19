// Candidate for 0x005AEE70 GraphicsStructures::PHYToBlueprintBuilder::BeginJoint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
struct PHYToBlueprintBuilder {
    int pad0[11];   // 0x00-0x2B
    int unk2C;      // 0x2C
    void BeginJoint();
};
}

// FUNCTION: 0x005AEE70
void GraphicsStructures::PHYToBlueprintBuilder::BeginJoint()
{
    unk2C = -1;
}
