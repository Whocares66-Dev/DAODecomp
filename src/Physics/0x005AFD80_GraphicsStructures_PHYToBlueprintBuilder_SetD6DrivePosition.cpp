#include <xmmintrin.h>

struct PHYToBlueprintBuilderData {
    char pad0[0x170];
    __m128 d6Position;
};

namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetD6DrivePosition(const __m128* position);
private:
    char pad0[0x28];
    PHYToBlueprintBuilderData* data28;
};
}

// FUNCTION: 0x005AFD80
void GraphicsStructures::PHYToBlueprintBuilder::SetD6DrivePosition(const __m128* position)
{
    PHYToBlueprintBuilderData* d = data28;
    if (d) {
        d->d6Position = *position;
    }
}
