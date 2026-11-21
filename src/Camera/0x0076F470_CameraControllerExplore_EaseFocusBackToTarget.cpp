#include <xmmintrin.h>
#include <math.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

namespace Camera {
class VectorEase {
public:
    void Start(const __m128* from, const __m128* to, float seconds);
    int pad0[0x60 / 4];
};
}

class CameraControllerExplore {
public:
    void ClearPan();
    void EaseFocusBackToTarget(unsigned int target);
    int pad0[0x70 / 4];
    Math::Vector4f focus;
    int pad1[(0x120 - 0x80) / 4];
    Math::Vector4f flatRight;
    Camera::VectorEase focusEase;
    static float s_focusEaseSeconds;
    static float s_focusEaseMinSeconds;
};

__forceinline float Distance(const __m128* a, const __m128* b)
{
    Math::Vector4f d;
    *(__m128*)&d = _mm_sub_ps(_mm_load_ps((const float*)b), _mm_load_ps((const float*)a));
    return (float)sqrt((float)((d.y * d.y + d.x * d.x) + d.z * d.z));
}

// FUNCTION: 0x0076F470
void CameraControllerExplore::EaseFocusBackToTarget(unsigned int target)
{
    const __m128* to = (const __m128*)(target + 0x120);
    const __m128* from = (const __m128*)&focus;
    float dist = Distance(to, from);
    if (dist <= 60.0) {
        double v = (1.0 - dist / 60.0) * s_focusEaseSeconds;
        float seconds = (s_focusEaseMinSeconds < v) ? v : s_focusEaseMinSeconds;
        focusEase.Start(from, to, seconds);
        ClearPan();
        return;
    }
    ClearPan();
}

