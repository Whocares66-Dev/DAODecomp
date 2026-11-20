#include <xmmintrin.h>

namespace Physics { class ShapePrototype; }
namespace GraphicsStructures {
class PHYToBlueprintBuilder {
public:
    void SetShapeBoxDimensions(float x, float y, float z);
private:
    int pad0[8];
    Physics::ShapePrototype* unk20;
    int unk24;
};
}

// FUNCTION: 0x005AF860
void GraphicsStructures::PHYToBlueprintBuilder::SetShapeBoxDimensions(float x, float y, float z)
{
    if (unk20 != 0 && unk24 == 2) {
        float v[4];
        v[0] = x;
        v[1] = y;
        v[2] = z;
        *(__m128*)((char*)unk20 + 0xe0) = *(__m128*)v;
    }
}
