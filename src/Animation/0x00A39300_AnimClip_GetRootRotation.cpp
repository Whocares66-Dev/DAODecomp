#include <xmmintrin.h>

namespace Gff4 {
struct StructReader {
    unsigned int* image;
    unsigned int imageSize;
    __declspec(noinline) bool HasGff4Header();
};
}

// helper (its own file matches 0x00A38EA0)
__declspec(noinline) bool Gff4::StructReader::HasGff4Header()
{
    unsigned int* p = image;
    if (p != 0 && imageSize > 0x1c && p[0] == 0x20464647 && p[1] == 0x302e3456) {
        return true;
    }
    return false;
}

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    Quaternion() {}
    ~Quaternion() {}
    Quaternion(const Quaternion& o) { x = o.x; y = o.y; z = o.z; w = o.w; }
    Quaternion& operator=(const Quaternion& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
    static Quaternion Multiply(const Quaternion& a, const Quaternion& b);
    Vec4 GetYAxis();
    static float Yaw(Quaternion* q);
    static float Pitch(Quaternion* q);
    static float Roll(Quaternion q);
    static Quaternion FromYawPitchRoll(float yaw, float pitch, float roll);
};

class AnimClip {
public:
    bool GetGobRotation(int timeMs, Quaternion* out);
    bool GetRootRotation(int timeMs, const Quaternion* base, float scale, __m128* out);
};

// FUNCTION: 0x00A39300
bool AnimClip::GetRootRotation(int timeMs, const Quaternion* base, float scale, __m128* out)
{
    bool result = false;
    if (((Gff4::StructReader*)this)->HasGff4Header()) {
        Quaternion q;
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 0.0f;
        q.w = 1.0f;
        result = GetGobRotation(timeMs, &q);
        if (scale != 1.0f) {
            float yaw = Quaternion::Yaw(&q) * scale;
            float pitch = Quaternion::Pitch(&q) * scale;
            float roll = Quaternion::Roll(Quaternion(q)) * scale;
            q = Quaternion::FromYawPitchRoll(yaw, pitch, roll);
        }
        *out = *(__m128*)&Quaternion::Multiply(q, *base).GetYAxis();
    }
    return result;
}
