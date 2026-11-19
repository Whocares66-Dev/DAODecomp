// Candidate for 0x005AF570 GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectCollisionGroup. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
struct PHYToBlueprintBuilderTarget {
    int pad0[0x60 / 4];   // 0x00-0x5F
    unsigned int unk60;   // 0x60
};

class PHYToBlueprintBuilder {
public:
    void SetCollisionObjectCollisionGroup(unsigned int group);
private:
    int pad0[7];                              // 0x00-0x1B
    PHYToBlueprintBuilderTarget* unk1C;       // 0x1C
};
}

// FUNCTION: 0x005AF570
void GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectCollisionGroup(unsigned int group)
{
    unk1C->unk60 = group;
}
