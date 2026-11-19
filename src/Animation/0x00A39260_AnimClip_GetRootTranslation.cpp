#include <xmmintrin.h>

namespace Gff4 {
struct StructReader {
    unsigned int* image;
    unsigned int imageSize;
    __declspec(noinline) bool HasGff4Header();
};
}

// body of 0x00A38EA0 (matched in its own file); kept here so the call clobbers are known
__declspec(noinline) bool Gff4::StructReader::HasGff4Header()
{
    unsigned int* p = image;
    if (p != 0 && imageSize > 0x1c && p[0] == 0x20464647 && p[1] == 0x302e3456) {
        return true;
    }
    return false;
}

class Quaternion {
public:
    static float* RotateVector(float* out, const Quaternion* q, const float* v);
};

class AnimClip {
public:
    bool GetGobTranslation(int timeMs, float* out);
    bool GetRootTranslation(int timeMs, const __m128* base, const Quaternion* q, float scale, __m128* out);
};

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

// FUNCTION: 0x00A39260
bool AnimClip::GetRootTranslation(int timeMs, const __m128* base, const Quaternion* q, float scale, __m128* out)
{
    bool result = false;
    if (((Gff4::StructReader*)this)->HasGff4Header()) {
        Vec4 zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        result = GetGobTranslation(timeMs, (float*)&zero);
        Vec4 rot;
        float* r = Quaternion::RotateVector((float*)&rot, q, (float*)&zero);
        Vec4 scaled;
        scaled.x = r[0] * scale;
        scaled.y = r[1] * scale;
        scaled.z = r[2] * scale;
        *out = _mm_add_ps(*base, *(const __m128*)&scaled);
    }
    return result;
}
