#include <xmmintrin.h>

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetJointLocalNormals(__m128* a, __m128* b);
private:
    char pad0[0x28];
    __m128* unk28;
};
}

// FUNCTION: 0x005AFCB0
void GraphicsStructures::PHYToBlueprintBuilder::SetJointLocalNormals(__m128* a, __m128* b)
{
    __m128* p = unk28;
    if (p) {
        p[1] = *a;
        p[2] = *b;
    }
}
