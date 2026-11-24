#include <xmmintrin.h>
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#include "Quaternion.h"  // verified class header (tools/adopt.py)


// body of 0x00A38EA0 (matched in its own file); kept here so the call clobbers are known
__declspec(noinline) int Gff4::StructReader::HasGff4Header()
{
    unsigned int* p = (unsigned int*)image;
    if (p != 0 && imageSize > 0x1c && p[0] == 0x20464647 && p[1] == 0x302e3456) {
        return true;
    }
    return false;
}


class AnimClip {
public:
    bool GetGobTranslation(int timeMs, float* out);
    bool GetRootTranslation(int timeMs, const __m128* base, const Quaternion* q, float scale, __m128* out);
};


// FUNCTION: 0x00A39260
bool AnimClip::GetRootTranslation(int timeMs, const __m128* base, const Quaternion* q, float scale, __m128* out)
{
    bool result = false;
    if ((unsigned char)((Gff4::StructReader*)this)->HasGff4Header()) {
        Math::Float4 zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        result = GetGobTranslation(timeMs, (float*)&zero);
        // a POD output buffer: a vector with a constructor here schedules the x87 product differently
        AxisVector3 rot;
        float* r = (float*)Quaternion::RotateVector((Vector3*)&rot, q, (const Vector3*)&zero);
        Math::Float4 scaled;
        scaled.x = r[0] * scale;
        scaled.y = r[1] * scale;
        scaled.z = r[2] * scale;
        *out = _mm_add_ps(*base, *(const __m128*)&scaled);
    }
    return result;
}
