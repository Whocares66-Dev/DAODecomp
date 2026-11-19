#include <xmmintrin.h>

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetD6DriveAngularVelocity(const __m128* v);
private:
    int pad0[10];
    unsigned char* unk28;
};
}

struct PHYD6Drive {
    int pad0[0x1a0 / 4];
    __m128 angularVelocity;
};

// FUNCTION: 0x005AFDC0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveAngularVelocity(const __m128* v)
{
    PHYD6Drive* d = (PHYD6Drive*)unk28;
    if (d) {
        d->angularVelocity = *v;
    }
}
