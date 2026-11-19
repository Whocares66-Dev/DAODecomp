#include <xmmintrin.h>

namespace Camera {
class VectorEase {
public:
    __m128 from;
    __m128 to;
    float length;
    int pad0[(0x30 - 0x24) / 4];
    __m128 current;
    int pad1[(0x50 - 0x40) / 4];
    float elapsed;
    int pad2[(0x58 - 0x54) / 4];
    unsigned char active;

    void Start(const __m128* from, const __m128* to, float seconds);
};
}

// FUNCTION: 0x0076EE00
void Camera::VectorEase::Start(const __m128* from, const __m128* to, float seconds)
{
    this->from = *from;
    _mm_store_ps((float*)&this->to, *to);
    this->length = seconds;
    this->elapsed = 0.0f;
    if (seconds > 0.0f) {
        _mm_store_ps((float*)&this->current, *from);
        this->active = 1;
        return;
    }
    _mm_store_ps((float*)&this->current, *to);
    this->active = 0;
}
