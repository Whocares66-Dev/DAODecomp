#include <xmmintrin.h>

namespace GraphicsStructures {

class ILight {
public:
    virtual ~ILight();
    virtual void MarkPriority();
    virtual void GetPosition(float *pos);
};

class ObjectNodeLight {
public:
    int pad0[0x180 / 4];
    ILight light;
    bool PassesRoomTest(int roomId);
};

class ObjectNodeLightProbe : public ObjectNodeLight {
public:
    float score;
    void Score(float *pos, int unused, int roomA, int roomB);
};

}

namespace Math {
float __cdecl FastSqrt(float x);
}

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

// FUNCTION: 0x0053D3E0
void GraphicsStructures::ObjectNodeLightProbe::Score(float *pos, int unused, int roomA, int roomB)
{
    if (!PassesRoomTest(roomA)) {
        if (roomB == -1 || !PassesRoomTest(roomB)) {
            score = 0.0f;
            return;
        }
    }
    Vec4f d;
    Vec4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    light.GetPosition(&v.x);
    _mm_store_ps(&d.x, _mm_sub_ps(_mm_load_ps(&v.x), _mm_load_ps(pos)));
    float s = Math::FastSqrt((d.x * d.x + d.y * d.y) + d.z * d.z);
    if (s == 0.0f) {
        s = 9.999999747378752e-06f;
    }
    float r;
    __m128 t = _mm_load_ss(&s);
    _mm_store_ss(&r, _mm_rcp_ss(t));
    r = (float)((2.0 - r * s) * r);
    score = r;
}
