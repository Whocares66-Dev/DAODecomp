#include <xmmintrin.h>

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
};
}

class Vector3 {
public:
    static bool NotEquals(const Vector3* a, const Vector3* b);
};

class SoundManager {
public:
    Math::Vector4f listenerPosition;
    char pad0[0x38 - 0x10];
    float listenerBalance;

    bool SetListenerPosition(float* camera, float* player);
};

static __forceinline __m128 AddV(const __m128& a, const __m128& b) { return _mm_add_ps(a, b); }

// FUNCTION: 0x005B6390
bool SoundManager::SetListenerPosition(float* camera, float* player)
{
    float cx = camera[0];
    Math::Vector4f pos;
    pos.x = cx;
    pos.y = camera[1];
    pos.z = camera[2];
    bool result = false;
    if (player != 0) {
        float b = listenerBalance;
        __m128 pv = *(__m128*)player;
        __m128 d = _mm_sub_ps(*(__m128*)camera, pv);
        Math::Vector4f s;
        Math::Vector4f dd;
        _mm_store_ps(&dd.x, d);
        s.x = dd.x * b;
        s.y = dd.y * b;
        s.z = dd.z * b;
        _mm_store_ps(&pos.x, AddV(*(__m128*)player, *(__m128*)&s));
    }
    if (Vector3::NotEquals((const Vector3*)&pos, (const Vector3*)this)) {
        _mm_store_ps(&listenerPosition.x, _mm_load_ps(&pos.x));
        result = true;
    }
    return result;
}
