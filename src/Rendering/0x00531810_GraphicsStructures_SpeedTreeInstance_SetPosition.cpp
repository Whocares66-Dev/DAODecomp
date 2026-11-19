#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    int pad0[8];
    Math::Vector4f position;
    void SetPosition(void* position);
    void UpdateRenderTransform();
    void UpdateYawVector();
};
}

// FUNCTION: 0x00531810
void GraphicsStructures::SpeedTreeInstance::SetPosition(void* pos)
{
    __m128 v = _mm_load_ps((float*)pos);
    _mm_store_ps((float*)&position, v);
    UpdateRenderTransform();
    UpdateYawVector();
}
