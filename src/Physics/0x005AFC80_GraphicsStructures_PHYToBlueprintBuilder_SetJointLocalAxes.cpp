#include <xmmintrin.h>

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetJointLocalAxes(const __m128* a, const __m128* b);
private:
    char pad0[0x28];
    __m128* unk28;
};
}

// FUNCTION: 0x005AFC80
void GraphicsStructures::PHYToBlueprintBuilder::SetJointLocalAxes(const __m128* a, const __m128* b)
{
    __m128* p = unk28;
    if (p) {
        p[3] = *a;
        p[4] = *b;
    }
}
