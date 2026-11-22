#include <windows.h>
#include <xmmintrin.h>

namespace Math {
class __declspec(align(16)) Vector4f {
public:
    float x, y, z, w;
    void* NormalizedW(float* source);
    Vector4f* NormalizeW();
    static void* UnitZW();
};
class Matrix4x4f {
public:
    static void* MultiplyVector4(float* out, float* matrix, float* v);
};
}

class Vector3 {
public:
    float x, y, z;
    __forceinline Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    static void* Normalized(void* out, void* v);
    static void* DivideScalar(void* out, void* v, float s);
    static __forceinline Vector3* UnitX() { static Vector3 s_vector(1,0,0); return &s_vector; }
    static __forceinline Vector3* UnitY() { static Vector3 s_vector(0,1,0); return &s_vector; }
    static void* RotateAboutAxis(void* out, void* v, void* axis, float angle);
};

class Quaternion {
public:
    static void* RotateVector(void* out, void* q, void* v);
};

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
    Math::Vector4f targetPosition;
    char pad5[0x470 - 0x390];
    Math::Vector4f inheritPosition;
    Math::Vector4f previousInheritPosition;
    Math::Vector4f worldRotation;

    void Birth(float* outPositionAndVelocity, const float* position, const float* direction, bool directionGiven);
};

}

extern unsigned int g_randomState;
extern char* g_graphics;


// FUNCTION: 0x0053F980
void GraphicsStructures::ObjectNodeEmitter::Birth(float* outPositionAndVelocity, const float* position, const float* direction, bool directionGiven)
{
    Math::Vector4f pos;
    Math::Vector4f vel;
    struct { Math::Vector4f mat, tmp; } work;
    #define d s
    Math::Vector4f s;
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
        float* r = (float*)Math::Matrix4x4f::MultiplyVector4((float*)&work.mat, (float*)&this->matrix60, (float*)&s);
        work.tmp.x = r[0]; work.tmp.y = r[1]; work.tmp.z = r[2]; work.tmp.w = r[3];
        work.tmp.NormalizeW();
        *(__m128*)&pos = *(__m128*)&work.tmp;
        float* rv = (float*)Quaternion::RotateVector(&work.mat, &this->worldRotation, &vel);
        *(__m128*)&vel = *(__m128*)rv;
    } else {
        *(__m128*)&pos = *(const __m128*)position;
        if (directionGiven) {
            *(__m128*)&vel = *(const __m128*)direction;
        } else {
            float* r = (float*)Math::Matrix4x4f::MultiplyVector4((float*)&work.mat, (float*)&this->matrix60, (float*)Math::Vector4f::UnitZW());
            vel.NormalizedW(r);
        }
    }
    if ((this->emitterBlueprint->flags131 & 0x80) != 0) {
        *(__m128*)&d = _mm_sub_ps(*(__m128*)&this->targetPosition, *(__m128*)&pos);
        float* r = (float*)Vector3::Normalized(&work.mat, &d);
        *(__m128*)&vel = *(__m128*)r;
    }
    if (this->f36C != 0.0) {
        g_randomState = g_randomState * 0x343fd + 0x269ec3;
        int r = (g_randomState >> 0x10) & 0x7fff;
        Vector3* axis = Vector3::UnitX();
        float scale = (float)((double)r * 6.103701889514923e-05 - 1.0) * this->f36C;
        float* rr = (float*)Vector3::RotateAboutAxis(&d, &vel, Quaternion::RotateVector(&work.mat, &this->worldRotation, axis), scale);
        *(__m128*)&vel = *(__m128*)rr;
    }
    if (this->f370 != 0.0) {
        g_randomState = g_randomState * 0x343fd + 0x269ec3;
        int r = (g_randomState >> 0x10) & 0x7fff;
        Vector3* axis = Vector3::UnitY();
        float scale = (float)((double)r * 6.103701889514923e-05 - 1.0) * this->f370;
        float* rr = (float*)Vector3::RotateAboutAxis(&d, &vel, Quaternion::RotateVector(&work.mat, &this->worldRotation, axis), scale);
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
        float* dv = (float*)Vector3::DivideScalar(&work.mat, &d, dt);
        __m128 result = _mm_add_ps(*(__m128*)dv, *(__m128*)&vel);
        _mm_store_ps(outPositionAndVelocity, *(__m128*)&pos);
        _mm_store_ps(outPositionAndVelocity + 4, result);
    } else {
        *(__m128*)outPositionAndVelocity = *(__m128*)&pos;
        *(__m128*)(outPositionAndVelocity + 4) = *(__m128*)&vel;
    }
}
