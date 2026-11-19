#include <xmmintrin.h>

namespace GraphicsStructures {
class ObjectNode {
public:
    virtual ~ObjectNode();
    virtual void CopyLocalTransformFrom(const void *other);
    char pad0[0x180 - 0x04];
};
}

// FUNCTION: 0x0055DE60
void GraphicsStructures::ObjectNode::CopyLocalTransformFrom(const void *other)
{
    if (other != 0) {
        const char *s = (const char *)other;
        char *d = (char *)this;
        *(float *)(d + 0xe0) = *(const float *)(s + 0xe0);
        *(float *)(d + 0xe4) = *(const float *)(s + 0xe4);
        *(float *)(d + 0xe8) = *(const float *)(s + 0xe8);
        *(float *)(d + 0xec) = *(const float *)(s + 0xec);
        *(float *)(d + 0xf0) = *(const float *)(s + 0xf0);
        *(float *)(d + 0xf4) = *(const float *)(s + 0xf4);
        *(float *)(d + 0xf8) = *(const float *)(s + 0xf8);
        *(float *)(d + 0xfc) = *(const float *)(s + 0xfc);
        *(__m128 *)(d + 0x100) = *(const __m128 *)(s + 0x100);
        *(__m128 *)(d + 0x110) = *(const __m128 *)(s + 0x110);
        *(__m128 *)(d + 0x120) = *(const __m128 *)(s + 0x120);
        *(__m128 *)(d + 0x130) = *(const __m128 *)(s + 0x130);
        *(__m128 *)(d + 0x140) = *(const __m128 *)(s + 0x140);
        *(__m128 *)(d + 0x20) = *(const __m128 *)(s + 0x20);
        *(__m128 *)(d + 0x30) = *(const __m128 *)(s + 0x30);
        *(__m128 *)(d + 0x40) = *(const __m128 *)(s + 0x40);
        *(__m128 *)(d + 0x50) = *(const __m128 *)(s + 0x50);
        *(__m128 *)(d + 0x60) = *(const __m128 *)(s + 0x60);
        *(__m128 *)(d + 0x70) = *(const __m128 *)(s + 0x70);
        *(__m128 *)(d + 0x80) = *(const __m128 *)(s + 0x80);
        *(__m128 *)(d + 0x90) = *(const __m128 *)(s + 0x90);
        *(__m128 *)(d + 0xa0) = *(const __m128 *)(s + 0xa0);
        *(__m128 *)(d + 0xb0) = *(const __m128 *)(s + 0xb0);
        *(__m128 *)(d + 0xc0) = *(const __m128 *)(s + 0xc0);
        *(__m128 *)(d + 0xd0) = *(const __m128 *)(s + 0xd0);
    }
}
