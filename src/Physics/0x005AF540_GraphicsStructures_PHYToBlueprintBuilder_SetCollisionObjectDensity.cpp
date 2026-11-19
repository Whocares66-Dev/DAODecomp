// Candidate for 0x005AF540 GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectDensity. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
struct PHYBlueprintData {
    int pad0[0x58 / 4];   // 0x00-0x57
    float density;        // 0x58
};

class PHYToBlueprintBuilder {
public:
    void SetCollisionObjectDensity(float density);
private:
    int pad0[7];                // 0x00-0x1B
    PHYBlueprintData* unk1C;    // 0x1C
};
}

// FUNCTION: 0x005AF540
void GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectDensity(float density)
{
    unk1C->density = density;
}
