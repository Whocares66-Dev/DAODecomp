#pragma once
// GraphicsStructures::SpriteParticle: one billboard particle, 0x80 bytes,
// 16-aligned (Array<SpriteParticle>::operator[] 0x005502B0 strides 0x80).
// Members from the constructor 0x0057BD40 (zeroes x, y, z of the five vectors
// at +0x00, +0x10, +0x40, +0x50, +0x60, the floats +0x20..+0x30 and +0x70, the
// bytes +0x74/+0x75) and the matched users. The vectors are __m128: their users
// load and store them whole with movaps, and a particle is copied with one rep
// movsd (ObjectNodeEmitterSprite<PhysicsSpriteParticle>::RemoveParticleSwapLast
// 0x005521E0), so the type is trivially copyable (Math::Vector4f's operator= is
// a user member). The destructor is out of line and empty:
// PhysicsSpriteParticle's destructor 0x00553FF0 calls it (folded with
// folded no op 0x005BDCF0).
#include <xmmintrin.h>

struct Vector3f;

namespace GraphicsStructures
{
class SpriteParticle
{
  public:
    // The axes copied into the caller's vector (FillQuadsTangentVertex 0x0055110B passes the vectors it hands
    // on to the vertices, with no temporary).
    void GetAxisA(Vector3f &out);                             // 0x0057BD90 (a copy of +0x40)
    void GetAxisB(Vector3f &out);                             // 0x0057BDB0 (a copy of +0x50)
    void GetNormal(Vector3f &out);                            // 0x0057BDD0 (a copy of +0x60)
    static float s_twoPi;                                     // 0x00BF8BF0
    SpriteParticle();                                         // 0x0057BD40
    ~SpriteParticle();                                        // folded with the shared no-op 0x005BDCF0
    inline __declspec(noinline) float GetPercentLifeElapsed() // 0x0053F380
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
    void Update(void *updateContext, void *params, float dt); // 0x0057BF30
    void ApplyMovementSpread(void *params, void *unused,
                             float dt) __restrict;                                                 // 0x0057C340
    void InitOrientation(void *updateContext, void *params, float base, float range, void *frame); // 0x0057C520
    void UpdateOrientation(void *updateContext, void *params,
                           float dt); // 0x0057C7B0

    __m128 position;        // +0x00
    __m128 velocity;        // +0x10
    float age;              // +0x20 (negative: dead)
    float inverseLife;      // +0x24 (age * inverseLife >= 1: dead)
    float scale;            // +0x28
    float rotationSpeed;    // +0x2C
    float flipbookPosition; // +0x30
    char pad34[0xC];
    union {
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
typedef char SpriteParticle_size_0x80[sizeof(GraphicsStructures::SpriteParticle) == 0x80 ? 1 : -1];
