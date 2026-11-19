#include <xmmintrin.h>

namespace Physics {
class RigidBodyPrototype;
}

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetPulleyPoints(const __m128* a, const __m128* b);
private:
    int pad0[7];
    Physics::RigidBodyPrototype* unk1C;
    int unk20;
    int unk24;
    void* unk28;
};
}

// FUNCTION: 0x005AFDE0
void GraphicsStructures::PHYToBlueprintBuilder::SetPulleyPoints(const __m128* a, const __m128* b)
{
    if (unk28 != 0) {
        *(__m128*)((char*)unk28 + 0xa0) = *a;
        *(__m128*)((char*)unk28 + 0xb0) = *b;
    }
}
