#pragma once
// Drafted by tools/gen_headers.py for GraphicsStructures::MeshParticle: verify
// and fix; every line is from what matched files prove. sizeof 0x60
// (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "Math/Vector4f.h"
#include <stddef.h>
class EmitterParams;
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
                             float dt) __restrict; // 0x005ACB00
    void GetOrientation(float *outQuat, const float *dir); // 0x005ACA20
    void InitRoll(void *unused, const EmitterParams *params, float base, float range,
                  const Quaternion *emitterRotation); // 0x005AC9A0
    __forceinline MeshParticle &operator=(const MeshParticle &o)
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
    MeshParticle();                                                                                  // 0x005AC5A0
    void Update(const EmitterUpdateContext *emitter, const EmitterParameters *properties, float dt); // 0x005AC5E0
    void UpdateSpinAndMovementSpread(void *emitter, void *params,
                                     float dt); // 0x005ACCE0

    Math::Vector4f position;     // +0x0 structs.csv
    Math::Vector4f velocity;     // +0x10 structs.csv
    float age;                   // +0x20 structs.csv
    float inverseLife;           // +0x24 structs.csv
    float scale;                 // +0x28 structs.csv
    float rotationSpeed;         // +0x2C structs.csv
    float flipbookPosition;      // +0x30 structs.csv
                                 // +0x34 alignment padding (a copy leaves it)
    Math::Vector4f spinAxis;     // +0x40 structs.csv
    float spinAngle;             // +0x50 structs.csv
    bool movementSpreadDisabled; // +0x54 structs.csv
};
} // namespace GraphicsStructures
typedef char
    GraphicsStructures__MeshParticle_off_position[offsetof(GraphicsStructures::MeshParticle, position) == 0x0 ? 1 : -1];
typedef char GraphicsStructures__MeshParticle_off_velocity[offsetof(GraphicsStructures::MeshParticle, velocity) == 0x10
                                                               ? 1
                                                               : -1];
typedef char GraphicsStructures__MeshParticle_off_age[offsetof(GraphicsStructures::MeshParticle, age) == 0x20 ? 1 : -1];
typedef char GraphicsStructures__MeshParticle_off_inverseLife
    [offsetof(GraphicsStructures::MeshParticle, inverseLife) == 0x24 ? 1 : -1];
typedef char
    GraphicsStructures__MeshParticle_off_scale[offsetof(GraphicsStructures::MeshParticle, scale) == 0x28 ? 1 : -1];
typedef char GraphicsStructures__MeshParticle_off_rotationSpeed
    [offsetof(GraphicsStructures::MeshParticle, rotationSpeed) == 0x2C ? 1 : -1];
typedef char GraphicsStructures__MeshParticle_off_flipbookPosition
    [offsetof(GraphicsStructures::MeshParticle, flipbookPosition) == 0x30 ? 1 : -1];
typedef char GraphicsStructures__MeshParticle_off_spinAxis[offsetof(GraphicsStructures::MeshParticle, spinAxis) == 0x40
                                                               ? 1
                                                               : -1];
typedef char
    GraphicsStructures__MeshParticle_off_spinAngle[offsetof(GraphicsStructures::MeshParticle, spinAngle) == 0x50 ? 1
                                                                                                                 : -1];
typedef char GraphicsStructures__MeshParticle_off_movementSpreadDisabled
    [offsetof(GraphicsStructures::MeshParticle, movementSpreadDisabled) == 0x54 ? 1 : -1];
typedef char GraphicsStructures__MeshParticle_size[sizeof(GraphicsStructures::MeshParticle) == 0x60 ? 1 : -1];
