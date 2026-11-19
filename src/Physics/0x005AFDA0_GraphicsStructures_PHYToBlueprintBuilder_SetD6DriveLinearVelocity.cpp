#include <xmmintrin.h>

namespace GraphicsStructures {
struct PHYToBlueprintBuilderData {
    int pad0[0x190 / 4];
    __m128 d6LinearVelocity;
};

class PHYToBlueprintBuilder {
public:
    void SetD6DriveLinearVelocity(const __m128& v);
private:
    int pad0[0x28 / 4];
    PHYToBlueprintBuilderData* data;
};
}

// FUNCTION: 0x005AFDA0
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DriveLinearVelocity(const __m128& v)
{
    if (data) {
        data->d6LinearVelocity = v;
    }
}
