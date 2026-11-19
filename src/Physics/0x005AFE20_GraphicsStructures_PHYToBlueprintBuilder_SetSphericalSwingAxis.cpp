#include <xmmintrin.h>

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetSphericalSwingAxis(void* axis);
private:
    char pad0[0x28];
    char* unk28;
};
}

// FUNCTION: 0x005AFE20
void GraphicsStructures::PHYToBlueprintBuilder::SetSphericalSwingAxis(void* axis)
{
    char* data = unk28;
    if (data != 0) {
        __m128 v = *(__m128*)axis;
        *(__m128*)(data + 0xa0) = v;
    }
}
