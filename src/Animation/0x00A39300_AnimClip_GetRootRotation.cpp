#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)

// helper (its own file matches 0x00A38EA0)
__declspec(noinline) int Gff4::StructReader::HasGff4Header()
{
    unsigned int* p = (unsigned int*)image;
    if (p != 0 && imageSize > 0x1c && p[0] == 0x20464647 && p[1] == 0x302e3456) {
        return true;
    }
    return false;
}

// Roll receives a four-float copy on the x86 argument stack.
struct RotationArgument : Quaternion {
    RotationArgument(const Quaternion& value) { Quaternion::operator=(value); }
    RotationArgument(const RotationArgument& value) { Quaternion::operator=(value); }
    ~RotationArgument() {}
};

class AnimClip {
public:
    bool GetGobRotation(int timeMs, Quaternion* out);
    bool GetRootRotation(int timeMs, const Quaternion* base, float scale, __m128* out);
};

// FUNCTION: 0x00A39300
bool AnimClip::GetRootRotation(int timeMs, const Quaternion* base, float scale, __m128* out)
{
    typedef Vector3* (Quaternion::*AxisWriter)(Vector3*);
    typedef AxisVector3 (Quaternion::*AxisGetter)();
    const AxisGetter getYAxis = reinterpret_cast<AxisGetter>(
        static_cast<AxisWriter>(&Quaternion::GetYAxis));
    bool result = false;
    if ((unsigned char)((Gff4::StructReader*)this)->HasGff4Header()) {
        Quaternion q;
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 0.0f;
        q.w = 1.0f;
        result = GetGobRotation(timeMs, &q);
        if (scale != 1.0f) {
            float yaw = Quaternion::Yaw(&q) * scale;
            float pitch = Quaternion::Pitch(&q) * scale;
            typedef float (__cdecl *RollFunction)(RotationArgument);
            float roll = reinterpret_cast<RollFunction>(&Quaternion::Roll)(RotationArgument(q)) * scale;
            q = Quaternion::FromYawPitchRoll(yaw, pitch, roll);
        }
        Quaternion product;
        *out = *(__m128*)&(Quaternion::Multiply(&product, q, *base)->*getYAxis)();
    }
    return result;
}
