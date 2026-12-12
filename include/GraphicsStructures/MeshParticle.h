#pragma once
// GraphicsStructures::MeshParticle, 0x60 bytes, 16-byte aligned. The emitter
// copies each field separately, leaving the alignment gaps untouched.
#include "Math/Vector4f.h"
class Quaternion;

namespace GraphicsStructures
{
struct EmitterUpdateContext;
class EmitterParameters;

class MeshParticle
{
  public:
    static float s_twoPi; // 0x00BF9380
    void ApplyMovementSpread(const EmitterParameters *parameters, const EmitterUpdateContext *__restrict emitter,
                             float dt) __restrict;                             // 0x005ACB00
    void GetOrientation(Quaternion *outQuat, const Math::Vector4f *direction); // 0x005ACA20
    void InitRoll(const EmitterUpdateContext *emitter, const EmitterParameters *params, float base, float range,
                  const Quaternion *emitterRotation); // 0x005AC9A0
    MeshParticle &operator=(const MeshParticle &o)
    {
        position.v = o.position.v;
        velocity.v = o.velocity.v;
        age = o.age;
        inverseLife = o.inverseLife;
        scale = o.scale;
        rotationSpeed = o.rotationSpeed;
        flipbookPosition = o.flipbookPosition;
        spinAxis.v = o.spinAxis.v;
        spinAngle = o.spinAngle;
        movementSpreadDisabled = o.movementSpreadDisabled;
        return *this;
    }
    ~MeshParticle(); // out of line and empty (folded with 0x005BDCF0): a copy is member by member
    MeshParticle();  // 0x005AC5A0
    void Update(const EmitterUpdateContext *emitter, const EmitterParameters *properties, float dt); // 0x005AC5E0
    void UpdateSpinAndMovementSpread(const EmitterUpdateContext *emitter, const EmitterParameters *params,
                                     float dt); // 0x005ACCE0

    Math::Vector4f position;     // +0x00
    Math::Vector4f velocity;     // +0x10
    float age;                   // +0x20
    float inverseLife;           // +0x24
    float scale;                 // +0x28
    float rotationSpeed;         // +0x2C
    float flipbookPosition;      // +0x30
                                 // +0x34 alignment padding (a copy leaves it)
    Math::Vector4f spinAxis;     // +0x40
    float spinAngle;             // +0x50
    bool movementSpreadDisabled; // +0x54
};
} // namespace GraphicsStructures
