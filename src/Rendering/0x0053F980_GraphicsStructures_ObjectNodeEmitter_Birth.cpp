#include <windows.h>
#include <xmmintrin.h>
#define Vector4f MatrixVector4f
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
#undef Vector4f
#include "Quaternion.h"  // verified class header (tools/adopt.py)

struct __declspec(align(16)) EmitterVector : Math::Vector4f {
    void* FUN_00452EF0(float* source);
    Math::Vector4f* FUN_004D4650();
};
extern "C" void* FUN_0053DD30();
extern "C" Vector3* FUN_0053DFA0(Vector3* out, const Vector3* v, const Vector3* axis, float angle);
extern "C" void* FUN_004D47E0(void* out, void* v, float scale);

#pragma comment(linker, "/alternatename:?FUN_00452EF0@EmitterVector@@QAEPAXPAM@Z=?NormalizedW@Vector4f@Math@@QAEPAXPAM@Z")
#pragma comment(linker, "/alternatename:?FUN_004D4650@EmitterVector@@QAEPAVVector4f@Math@@XZ=?NormalizeW@Vector4f@Math@@QAEPAV12@XZ")
#pragma comment(linker, "/alternatename:_FUN_0053DD30=?UnitZW@Vector4f@Math@@SAPAXXZ")
#pragma comment(linker, "/alternatename:_FUN_0053DFA0=?RotateAboutAxis@Vector3@@SAPAV1@PAV1@PBV1@1M@Z")
#pragma comment(linker, "/alternatename:_FUN_004D47E0=?DivideScalar@Vector3@@SAPAXPAX0M@Z")

// The original caller also consumes the output pointer left in EAX.
typedef float* (__cdecl *MultiplyVectorReturningOutput)(float*, float*, float*);

namespace GraphicsStructures {

class ObjectNodeEmitterBlueprint {
public:
    char pad0[0x130];
    unsigned char flags130;
    unsigned char flags131;
    void SampleSpawnVolume(void* outPosition, void* outNormal);
};

class ObjectNodeEmitter {
public:
    char pad0[0x60];
    float matrix60[16];
    char pad1[0x310 - 0xa0];
    ObjectNodeEmitterBlueprint* emitterBlueprint;
    char pad2[0x34c - 0x314];
    float f34C;
    float f350;
    char pad3[0x36c - 0x354];
    float f36C;
    float f370;
    char pad4[0x380 - 0x374];
    EmitterVector targetPosition;
    char pad5[0x470 - 0x390];
    EmitterVector inheritPosition;
    EmitterVector previousInheritPosition;
    EmitterVector worldRotation;

    void Birth(float* outPositionAndVelocity, const float* position, const float* direction, bool directionGiven);
};

}

extern unsigned int g_randomState;
extern char* g_graphics;


// FUNCTION: 0x0053F980
void GraphicsStructures::ObjectNodeEmitter::Birth(float* outPositionAndVelocity, const float* position, const float* direction, bool directionGiven)
{
    EmitterVector pos;
    EmitterVector vel;
    struct { EmitterVector mat, tmp; } work;
    #define d s
    EmitterVector s;
    pos.x = 0.0;
    pos.y = 0.0;
    pos.z = 0.0;
    
    vel.x = 0.0;
    vel.y = 0.0;
    vel.z = 0.0;
    if ((this->emitterBlueprint->flags130 & 0x40) != 0) {
        this->emitterBlueprint->SampleSpawnVolume(&pos, &vel);

        s.x = pos.x;
        s.y = pos.y;
        s.z = pos.z;
        s.w = 1.0;
        float* r = reinterpret_cast<MultiplyVectorReturningOutput>(&Math::Matrix4x4f::MultiplyVector4)((float*)&work.mat, (float*)&this->matrix60, (float*)&s);
        work.tmp.x = r[0]; work.tmp.y = r[1]; work.tmp.z = r[2]; work.tmp.w = r[3];
        work.tmp.FUN_004D4650();
        *(__m128*)&pos = *(__m128*)&work.tmp;
        float* rv = (float*)Quaternion::RotateVector((Vector3*)&work.mat, (const Quaternion*)&this->worldRotation, (const Vector3*)&vel);
        *(__m128*)&vel = *(__m128*)rv;
    } else {
        *(__m128*)&pos = *(const __m128*)position;
        if (directionGiven) {
            *(__m128*)&vel = *(const __m128*)direction;
        } else {
            float* r = reinterpret_cast<MultiplyVectorReturningOutput>(&Math::Matrix4x4f::MultiplyVector4)((float*)&work.mat, (float*)&this->matrix60, (float*)FUN_0053DD30());
            vel.FUN_00452EF0(r);
        }
    }
    if ((this->emitterBlueprint->flags131 & 0x80) != 0) {
        *(__m128*)&d = _mm_sub_ps(*(__m128*)&this->targetPosition, *(__m128*)&pos);
        float* r = (float*)Vector3::Normalized((Vector3*)&work.mat, (const Vector3*)&d);
        *(__m128*)&vel = *(__m128*)r;
    }
    if (this->f36C != 0.0) {
        g_randomState = g_randomState * 0x343fd + 0x269ec3;
        int r = (g_randomState >> 0x10) & 0x7fff;
        Vector3* axis = Vector3::UnitX();
        float scale = (float)((double)r * 6.103701889514923e-05 - 1.0) * this->f36C;
        float* rr = (float*)FUN_0053DFA0((Vector3*)&d, (const Vector3*)&vel, Quaternion::RotateVector((Vector3*)&work.mat, (const Quaternion*)&this->worldRotation, axis), scale);
        *(__m128*)&vel = *(__m128*)rr;
    }
    if (this->f370 != 0.0) {
        g_randomState = g_randomState * 0x343fd + 0x269ec3;
        int r = (g_randomState >> 0x10) & 0x7fff;
        Vector3* axis = Vector3::UnitY();
        float scale = (float)((double)r * 6.103701889514923e-05 - 1.0) * this->f370;
        float* rr = (float*)FUN_0053DFA0((Vector3*)&d, (const Vector3*)&vel, Quaternion::RotateVector((Vector3*)&work.mat, (const Quaternion*)&this->worldRotation, axis), scale);
        *(__m128*)&vel = *(__m128*)rr;
    }
    g_randomState = g_randomState * 0x343fd + 0x269ec3;
    {
        int r = (g_randomState >> 0x10) & 0x7fff;
        float speed = (float)((double)r * 6.103701889514923e-05 - 1.0) * this->f350 + this->f34C;
        d.x = speed; d.y = speed; d.z = speed;
        *(__m128*)&vel = _mm_mul_ps(*(__m128*)&d, *(__m128*)&vel);
    }
    if ((this->emitterBlueprint->flags131 & 8) != 0) {
        float dt = *(float*)(g_graphics + 0x3c);
        *(__m128*)&d = _mm_sub_ps(*(__m128*)&this->inheritPosition, *(__m128*)&this->previousInheritPosition);
        float* dv = (float*)FUN_004D47E0(&work.mat, &d, dt);
        __m128 result = _mm_add_ps(*(__m128*)dv, *(__m128*)&vel);
        _mm_store_ps(outPositionAndVelocity, *(__m128*)&pos);
        _mm_store_ps(outPositionAndVelocity + 4, result);
    } else {
        *(__m128*)outPositionAndVelocity = *(__m128*)&pos;
        *(__m128*)(outPositionAndVelocity + 4) = *(__m128*)&vel;
    }
}
