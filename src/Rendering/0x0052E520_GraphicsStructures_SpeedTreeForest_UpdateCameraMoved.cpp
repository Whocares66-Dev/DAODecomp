#include <xmmintrin.h>

extern __m128 g_speedTreeCameraPosition;

namespace GraphicsStructures {
class SpeedTreeForest {
public:
    void UpdateCameraMoved();
    int pad0[0x48 / 4];
    unsigned int drawFlags;
    int pad1[(0x70 - 0x4C) / 4];
    __m128 cameraPos;
};
}

// FUNCTION: 0x0052E520
void GraphicsStructures::SpeedTreeForest::UpdateCameraMoved()
{
    unsigned int flags = this->drawFlags;
    if ((flags & 0x10000) != 0) {
        this->drawFlags = flags | 1;
        return;
    }
    __m128 d = _mm_sub_ps(g_speedTreeCameraPosition, this->cameraPos);
    this->drawFlags = flags & 0xfffffffe;
    float dist = (d.m128_f32[0] * d.m128_f32[0] + d.m128_f32[1] * d.m128_f32[1]) + d.m128_f32[2] * d.m128_f32[2];
    if (dist > 0.001f) {
        this->drawFlags |= 1;
    }
    this->cameraPos = g_speedTreeCameraPosition;
}
