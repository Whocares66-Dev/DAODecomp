#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
struct Vector3f {
    float x;
    float y;
    float z;
};
}

class Quaternion {
public:
    static Math::Vector4f* RotateVector(Math::Vector4f* out, const Math::Vector4f* q, const Math::Vector3f* v);
};

class AnimClip {
public:
    bool GetGobTranslation(int timeMs, void* out);
};

class RootMotion {
public:
    void Rebase(Math::Vector4f* a, Math::Vector4f* b);
private:
    Math::Vector4f unk00;
    Math::Vector4f baseOrientation;
    Math::Vector4f currentOrientation;
    char pad1[0x4];
    float translationScale;
    float yawScale;
    int clipTimeMs;
    AnimClip* clip;
};

// FUNCTION: 0x00A661E0
void RootMotion::Rebase(Math::Vector4f* a, Math::Vector4f* b)
{
    if (clip != 0) {
        float s;
        Math::Vector4f v;
        v.x = 0;
        v.y = 0;
        v.z = 0;
        clip->GetGobTranslation(clipTimeMs, &v);
        s = translationScale;
        Math::Vector4f buf;
        Math::Vector4f* r = Quaternion::RotateVector(&buf, &baseOrientation, (Math::Vector3f*)&v);
        Math::Vector4f d;
        d.x = r->x * s;
        d.y = r->y * s;
        d.z = r->z * s;
        *(__m128*)&unk00 = _mm_sub_ps(*(__m128*)a, *(__m128*)&d);
    }
}
