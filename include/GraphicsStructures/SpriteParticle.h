#pragma once
// GraphicsStructures::SpriteParticle: one billboard particle, 0x80 bytes,
// 16-aligned (Array<SpriteParticle>::operator[] 0x005502B0 strides 0x80).
// Members from the constructor 0x0057BD40 (zeroes x, y, z of the five vectors
// at +0x00, +0x10, +0x40, +0x50, +0x60, the floats +0x20..+0x30 and +0x70, the
// bytes +0x74/+0x75) and the matched users. Position and velocity use both
// SIMD and xyz access. RemoveParticleSwapLast (0x005521E0) moves the whole
// particle with one rep movsd. The destructor is out of line and empty:
// PhysicsSpriteParticle's destructor 0x00553FF0 calls it (folded with
// folded no op 0x005BDCF0).
#include <xmmintrin.h>
#include "Math/Vector3f.h"
class Quaternion;

namespace GraphicsStructures
{
class EmitterParameters;
struct EmitterUpdateContext;
class SpriteParticle
{
  public:
    // The axes copied into the caller's vector (FillQuadsTangentVertex 0x0055110B passes the vectors it hands
    // on to the vertices, with no temporary).
    void GetAxisA(Vector3f &out);  // 0x0057BD90 (a copy of +0x40)
    void GetAxisB(Vector3f &out);  // 0x0057BDB0 (a copy of +0x50)
    void GetNormal(Vector3f &out); // 0x0057BDD0 (a copy of +0x60)
    static float s_twoPi;          // 0x00BF8BF0
    SpriteParticle();              // 0x0057BD40
    ~SpriteParticle();             // folded with the shared no-op 0x005BDCF0
    // 0x0053F380: the age as a fraction of the life, 0 for a particle that never dies, 1 for a dead one. Inline: the
    // quad fills expand it, the ribbon's Fill (0x005850E0 / 0x00585940, its only callers) calls the out-of-line copy
    // and relies on its body (the blueprint is read once, after the call).
    float GetPercentLifeElapsed()
    {
        float zero = 0.0f;
        float r;
        if (inverseLife == -1.0f)
            r = zero;
        else if (age < zero)
            r = 1.0f;
        else
        {
            float elapsed = age;
            double p = elapsed * inverseLife;
            if (p >= 1.0f)
                r = 1.0f;
            else
                r = (float)p;
        }
        return r;
    }
    void Update(EmitterUpdateContext *updateContext, EmitterParameters *params, float dt); // 0x0057BF30
    void ApplyMovementSpread(EmitterParameters *params, EmitterUpdateContext *unused,
                             float dt) __restrict; // 0x0057C340
    void InitOrientation(EmitterUpdateContext *updateContext, EmitterParameters *params, float base, float range,
                         Quaternion *frame); // 0x0057C520
    void UpdateOrientation(EmitterUpdateContext *updateContext, EmitterParameters *params,
                           float dt); // 0x0057C7B0

    Vector3f position;      // +0x00
    Vector3f velocity;      // +0x10
    float age;              // +0x20 (negative: dead)
    float inverseLife;      // +0x24 (age * inverseLife >= 1: dead)
    float scale;            // +0x28
    float rotationSpeed;    // +0x2C
    float flipbookPosition; // +0x30
    char pad34[0xC];
    union {
        struct
        {
            // Vector3 routines read only the xyz lanes of each SIMD vector.
            __declspec(align(16)) Vector3 axisAXYZ;  // +0x40
            __declspec(align(16)) Vector3 axisBXYZ;  // +0x50
            __declspec(align(16)) Vector3 normalXYZ; // +0x60
        };
        __m128 axes[3]; // copied as a run of three vectors by Array<SpriteParticle>::SetCapacity
        struct
        {
            __m128 axisA;  // +0x40
            __m128 axisB;  // +0x50
            __m128 normal; // +0x60
        };
    };
    float roll;                  // +0x70
    bool movementSpreadDisabled; // +0x74
    unsigned char touchedWorld;  // +0x75 (1: hit the world, spawn a splat)
};
} // namespace GraphicsStructures
