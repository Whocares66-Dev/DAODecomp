#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)

// Extend the shared vector's declarations without duplicating its storage.
struct BoundsVector : Math::Vector4f {
    Math::Vector4f* FUN_004D4650();
};
#pragma comment(linker, "/alternatename:?FUN_004D4650@BoundsVector@@QAEPAVVector4f@Math@@XZ=?NormalizeW@Vector4f@Math@@QAEPAV12@XZ")

// This caller consumes the output pointer left in EAX by MultiplyVector4.
typedef float* (__cdecl *MultiplyVectorReturningOutput)(float*, float*, float*);

namespace GraphicsStructures {
class Object {
public:
    void GetBounds(float* minOut, float* maxOut, bool toWorld);
    void ComputeBoundsFromMeshNodes(float* minOut, float* maxOut);
private:
    char pad0[0x58];
    float scale;
    char pad1[0xfc - 0x5c];
    Math::Vector4f place;
    char pad2[0x11c - 0x10c];
    Math::Vector4f orientation;
    char pad3[0x13c - 0x12c];
    Math::Vector4f boundsMin;
    Math::Vector4f boundsMax;
};
}

// FUNCTION: 0x00549B80
void GraphicsStructures::Object::GetBounds(float* minOut, float* maxOut, bool toWorld)
{
    static unsigned int s_guard;
    static float s_epsilon;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_epsilon = 9.999999e-09f;
    }
    Math::Vector4f d;
    *(__m128*)&d = _mm_sub_ps(*(__m128*)&boundsMax, *(__m128*)&boundsMin);
    float len = d.x * d.x + d.y * d.y + d.z * d.z;
    if (len < s_epsilon) {
        reinterpret_cast<Object*>(reinterpret_cast<char*>(this) - 4)->ComputeBoundsFromMeshNodes(minOut, maxOut);
        *(__m128*)&boundsMin = *(__m128*)minOut;
        *(__m128*)&boundsMax = *(__m128*)maxOut;
    } else {
        float fVar2 = boundsMin.y;
        float fVar1 = boundsMin.z;
        minOut[0] = boundsMin.x;
        minOut[1] = fVar2;
        minOut[2] = fVar1;
        fVar1 = boundsMax.y;
        fVar2 = boundsMax.z;
        maxOut[0] = boundsMax.x;
        maxOut[1] = fVar1;
        maxOut[2] = fVar2;
    }
    if (toWorld) {
        Math::Vector4f sc;
        sc.x = scale;
        sc.y = scale;
        sc.z = scale;
        Math::Vector4f m[4];
        Math::Matrix4x4f::FromQuaternionTranslationScale((Math::Matrix4x4f*)&m, &orientation.x, &place.x, &sc.x);
        Math::Vector4f v;
        v.x = minOut[0];
        v.y = minOut[1];
        v.z = minOut[2];
        v.w = 1.0f;
        Math::Vector4f res;
        float* r = reinterpret_cast<MultiplyVectorReturningOutput>(&Math::Matrix4x4f::MultiplyVector4)((float*)&res, (float*)&m, (float*)&v);
        BoundsVector q;
        q.x = r[0];
        q.y = r[1];
        q.z = r[2];
        q.w = r[3];
        q.FUN_004D4650();
        *(__m128*)minOut = *(__m128*)&q;

        v.x = maxOut[0];
        v.y = maxOut[1];
        v.z = maxOut[2];
        v.w = 1.0f;
        r = reinterpret_cast<MultiplyVectorReturningOutput>(&Math::Matrix4x4f::MultiplyVector4)((float*)&res, (float*)&m, (float*)&v);
        q.x = r[0];
        q.y = r[1];
        q.z = r[2];
        q.w = r[3];
        q.FUN_004D4650();
        *(__m128*)maxOut = *(__m128*)&q;
    }
}
