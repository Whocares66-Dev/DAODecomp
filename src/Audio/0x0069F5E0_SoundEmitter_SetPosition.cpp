#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

class Vector3 {
public:
    static bool NotEquals(const void* a, const void* b);
};

class SoundEmitter {
public:
    void SetPosition(const Math::Vector4f* position);
    int pad0[7];
    unsigned char pad1;
    unsigned char dirty;
    short pad2[9];
    Math::Vector4f position;
};

// FUNCTION: 0x0069F5E0
void SoundEmitter::SetPosition(const Math::Vector4f* pos)
{
    const __m128* s = (const __m128*)pos;
    __m128* d = (__m128*)&position;
    if (Vector3::NotEquals(d, s)) {
        *d = *s;
        dirty = 1;
    }
}
