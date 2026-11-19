// Candidate for 0x005AF560 GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectType. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
struct PHYToBlueprintBuilderData {
    int pad0[20];   // 0x00-0x4F
    int unk50;      // 0x50
};

class PHYToBlueprintBuilder {
public:
    void SetCollisionObjectType(int type);
private:
    int pad0[7];                          // 0x00-0x1B
    PHYToBlueprintBuilderData* data1C;    // 0x1C
};
}

// FUNCTION: 0x005AF560
void GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectType(int type)
{
    data1C->unk50 = type;
}
