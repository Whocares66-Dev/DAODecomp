#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
};
}

class Vector3 {
public:
    static float* __cdecl Lerp(float* out, float* a, float* b, float t);
};

class Stub {
public:
    unsigned char GetByte_0xC();
};

class CClientExoApp {
public:
    int pad0[0xD8 / 4];
    Stub pausedFlag;
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    int pad0[0x120 / 4];
    float position[4];          // 0x120
    int pad1[(0xD10 - 0x130) / 4];
    Math::Vector4f mapIconPosition;       // 0xD10

    void* UpdateMapIconPosition(float dt);
};

// FUNCTION: 0x006A9480
void* CCCreature::UpdateMapIconPosition(float dt)
{
    if (dt >= 0.0f)
    {
        Math::Vector4f pos;
        pos.x = position[0];
        pos.y = position[1];
        pos.z = 0.0f;
        Math::Vector4f diff;
        *(__m128*)&diff = _mm_sub_ps(*(__m128*)&mapIconPosition, *(__m128*)&pos);
        float zero = 0.0f;
        float dist = sqrtf(diff.x * diff.x + diff.y * diff.y + zero * zero);
        if (dist > 10.0f)
        {
            *(__m128*)&mapIconPosition = *(__m128*)&pos;
            return &mapIconPosition;
        }
        float speed = 10.0f;
        if (!g_clientExoApp->pausedFlag.GetByte_0xC())
        {
            speed = (dist / 10.0f) * 5.0f + 5.0f;
        }
        float t2 = ((((((speed * dt) / dist) > 0.0f) ? ((speed * dt) / dist) : 0.0f) < 1.0f) ? ((((speed * dt) / dist) > 0.0f) ? ((speed * dt) / dist) : 0.0f) : 1.0f);
        float* r = Vector3::Lerp((float*)&diff, (float*)&mapIconPosition, (float*)&pos, t2);
        *(__m128*)&mapIconPosition = *(__m128*)r;
        return &mapIconPosition;
    }
    _ReadWriteBarrier();
    return &position;
}
