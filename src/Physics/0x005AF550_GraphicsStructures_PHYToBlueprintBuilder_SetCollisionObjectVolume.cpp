// Candidate for 0x005AF550 GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectVolume. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
struct PHYToBlueprintBuilderData {
    int pad0[0x5c / 4];   // 0x00-0x5B
    float volume;         // 0x5C
};

class PHYToBlueprintBuilder {
public:
    void SetCollisionObjectVolume(float volume);
private:
    int pad0[7];                          // 0x00-0x1B
    PHYToBlueprintBuilderData* data1C;    // 0x1C
};
}

// FUNCTION: 0x005AF550
void GraphicsStructures::PHYToBlueprintBuilder::SetCollisionObjectVolume(float volume)
{
    data1C->volume = volume;
}
