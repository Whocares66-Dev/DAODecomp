#include <xmmintrin.h>

class Math {
public:
    struct Vector4f {
        float x, y, z, w;
    };
    void* SineEaseVector(void* out, void* from, void* to, float t);
};

namespace Camera {
class VectorEase {
public:
    void Update(float dt);
    int pad0[0x10 / 4];
    Math::Vector4f to;
    float length;
    int pad1[(0x30 - 0x24) / 4];
    Math::Vector4f current;
    int pad2[(0x50 - 0x40) / 4];
    float elapsed;
    float fraction;
    unsigned char active;
    Math curve;
};
}

struct __declspec(align(16)) AlignedBuf {
    int v[4];
};

// FUNCTION: 0x0076F7F0
void Camera::VectorEase::Update(float dt)
{
    if (this->length > 0.0f && this->elapsed < this->length) {
        float t = this->elapsed + dt;
        this->elapsed = t;
        if (this->length < this->elapsed) {
            this->elapsed = this->length;
        }
        float f = this->elapsed / this->length;
        this->fraction = f;
        if (this->fraction >= 1.0f) {
            this->fraction = 1.0f;
            this->active = 0;
        }
        AlignedBuf buf;
        void* r = this->curve.SineEaseVector(&buf, this, &this->to, this->fraction);
        *(__m128*)&this->current = *(__m128*)r;
    }
}
