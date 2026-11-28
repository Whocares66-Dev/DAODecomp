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
