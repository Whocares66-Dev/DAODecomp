#include <xmmintrin.h>

struct PHYBlueprintJointData {
    char pad0[0x50];
    __m128 localAnchorA;
    __m128 localAnchorB;
};

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetJointLocalAnchors(const __m128* a, const __m128* b);
private:
    char pad0[0x28];
    PHYBlueprintJointData* unk28;
};
}

// FUNCTION: 0x005AFC50
void GraphicsStructures::PHYToBlueprintBuilder::SetJointLocalAnchors(const __m128* a, const __m128* b)
{
    PHYBlueprintJointData* d = unk28;
    if (d) {
        d->localAnchorA = *a;
        d->localAnchorB = *b;
    }
}
