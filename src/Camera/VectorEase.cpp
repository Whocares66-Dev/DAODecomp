#include "Camera/VectorEase.h"

struct __declspec(align(16)) AlignedBuf
{
    int v[4];
};

// From src/Camera/0x0076EE00_Camera_VectorEase_Start.cpp
// FUNCTION: 0x0076EE00
void Camera::VectorEase::Start(const __m128 *from, const __m128 *to, float seconds)
{
    this->from = *from;
    _mm_store_ps((float *)&this->to, *to);
    this->length = seconds;
    this->elapsed = 0.0f;
    if (seconds > 0.0f)
    {
        _mm_store_ps((float *)&this->current, *from);
        this->active = 1;
        return;
    }
    _mm_store_ps((float *)&this->current, *to);
    this->active = 0;
}

// From src/Camera/0x0076F7F0_Camera_VectorEase_Update.cpp
// FUNCTION: 0x0076F7F0
void Camera::VectorEase::Update(float dt)
{
    if (this->length > 0.0f && this->elapsed < this->length)
    {
        float t = this->elapsed + dt;
        this->elapsed = t;
        if (this->length < this->elapsed)
        {
            this->elapsed = this->length;
        }
        float f = this->elapsed / this->length;
        this->fraction = f;
        if (this->fraction >= 1.0f)
        {
            this->fraction = 1.0f;
            this->active = 0;
        }
        AlignedBuf buf;
        void *r = this->curve.EaseVector(&buf, this, &this->to, this->fraction);
        *(__m128 *)&this->current = *(__m128 *)r;
    }
}

// From src/Camera/0x0076F470_CameraControllerExplore_EaseFocusBackToTarget.cpp
#include <xmmintrin.h>
#include <math.h>
#include "Camera/VectorEase.h" // verified class header (tools/adopt.py)

class CameraControllerExplore
{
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

__forceinline float Distance(const __m128 *a, const __m128 *b)
{
    Math::Vector4f d;
    *(__m128 *)&d = _mm_sub_ps(_mm_load_ps((const float *)b), _mm_load_ps((const float *)a));
    return (float)sqrt((float)((d.y * d.y + d.x * d.x) + d.z * d.z));
}

// FUNCTION: 0x0076F470
void CameraControllerExplore::EaseFocusBackToTarget(unsigned int target)
{
    const __m128 *to = (const __m128 *)(target + 0x120);
    const __m128 *from = (const __m128 *)&focus;
    float dist = Distance(to, from);
    if (dist <= 60.0)
    {
        double v = (1.0 - dist / 60.0) * s_focusEaseSeconds;
        float seconds = (s_focusEaseMinSeconds < v) ? v : s_focusEaseMinSeconds;
        focusEase.Start(from, to, seconds);
        ClearPan();
        return;
    }
    ClearPan();
}

float CameraControllerExplore::s_focusEaseSeconds = 0.6f;
float CameraControllerExplore::s_focusEaseMinSeconds = 0.3f;
