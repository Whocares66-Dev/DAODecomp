#include "AtmosphereSky.h"
#include "Math/Matrix4x4f.h"

// FUNCTION: 0x0055C910
void AtmosphereSky::SetDefaults(int preset)
{
    m30 = 1.0f;
    m2c = 1.0f;
    m28 = 1.0f;
    m34 = 2.0f;
    m38 = 1.0f;
    m3c = 1.0f;
    m40 = 1.0f;
    m44 = 1.0f;
    m48 = 1.0f;
    m4c = 1.0f;
    m50 = -0.5f;
    m70 = 1.0f;
    m6c = 1.0f;
    m68 = 1.0f;
    m54 = 1.0f;
    m58 = 0.2f;
    m5c = -120.0f;
    m60 = 2.0f;
    m64 = 2.0f;
    m08 = 1.0f;
    m04 = 1.0f;
    m00 = 1.0f;
    m1c = 0.0f;
    m0c = 0.0f;
    m14 = 0.0f;
    m10 = 1.0f;
    m20 = 1.0f;
    m18 = 1.0f;
    m24 = 0.2f;

    const __m128 *id = static_cast<const __m128 *>(Math::Matrix4x4f::GetIdentity());
    Math::Vector4f up;
    _mm_store_ps(reinterpret_cast<float *>(&v120), _mm_load_ps(reinterpret_cast<const float *>(&id[0])));
    up.x = 0.0f;
    up.y = 1.0f;
    _mm_store_ps(reinterpret_cast<float *>(&v130), _mm_load_ps(reinterpret_cast<const float *>(&id[1])));
    up.z = 0.0f;
    _mm_store_ps(reinterpret_cast<float *>(&v140), _mm_load_ps(reinterpret_cast<const float *>(&id[2])));
    _mm_store_ps(reinterpret_cast<float *>(&v150), _mm_load_ps(reinterpret_cast<const float *>(&id[3])));
    memcpy(&v160, &up, sizeof(float) * 3);
    v160.w = 1.0f;
    static_cast<volatile float &>(m74) = 10.0f;
    m78 = 0.0f;
    m78 = 0.0f;
    m80 = 0.0f;
    m7c = 0.0f;

    switch (preset)
    {
    case 3:
        m34 = 7.0f;
        m40 = 20.0f;
        break;
    case 1:
        m34 = 1.0f;
        break;
    case 0:
        m4c = 0.0f;
        break;
    case 2:
        m34 = 7.0f;
        m3c = 2.0f;
        break;
    default:
        m34 = 2.0f;
        break;
    }

    m88 = 0.0f;
    unk84 = 1;
    Recompute(0, 0.0f, 1.0003000497817993f, 2.544999973274718e+25f, 0.0035000001080334187f);
    unk84 = 1;
}
