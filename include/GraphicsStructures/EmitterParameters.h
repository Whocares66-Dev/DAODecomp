#pragma once
// GraphicsStructures::EmitterParameters: the 0xE0-byte block at
// ObjectNodeEmitter+0x330, the emitter's live copy of its blueprint parameters
// (LoadLiveParametersFromBlueprint 0x0053EEB0 fills it; GetExportValue
// 0x0053DAD0 exports the addresses of its dwords). Constructor 0x0053E280
// zeroes it (memset 0xE0) and stores -1.0 at +0x64. Dwords nothing types are
// `unkNN` floats; named members are the export tags GetExportValueId
// 0x0055D770 maps to the dword GetExportValue returns ("Life", "Birthrate" ...); the three 16-byte vectors at +0x90,
// +0xC0 and +0xD0 are copied whole.
#include "Math/PointUA4f.h"
#include "Math/Vector4f.h"
namespace GraphicsStructures
{
class EmitterParameters
{
  public:
    EmitterParameters();                  // 0x0053E280
    unsigned char flags0;                 // +0x0 (the first three are the blueprint's flags130..132)
    unsigned char flags1;                 // +0x1
    unsigned char flags2;                 // +0x2
    unsigned char flags3;                 // +0x3
    int orientationMode;                  // +0x4
    int alignmentMode;                    // +0x8
    float birthrate;                      // +0xC
    float birthrateRange;                 // +0x10
    float life;                           // +0x14
    float lifeRange;                      // +0x18
    float initialSpeed;                   // +0x1C
    float initialSpeedRange;              // +0x20
    float acceleration;                   // +0x24
    float gravityMultiplier;              // +0x28
    float initialRotationSpeed;           // +0x2C
    float initialRotationSpeedRange;      // +0x30
    float rotationalAcceleration;         // +0x34
    float scaleRange;                     // +0x38
    float spawnSpreadX;                   // +0x3C
    float spawnSpreadY;                   // +0x40
    float movementSpreadX;                // +0x44
    float movementSpreadY;                // +0x48
    float invMovementSpreadUpdateDelay;   // +0x4C
    Math::Vector4f targetPosition;        // +0x50, target node world translation (0x00542440)
    float targetAttraction;               // +0x60
    float targetRadius;                   // +0x64
    float spawnAccumulator;               // +0x68 time/distance not yet spent on births (ObjectNodeEmitter update)
    Math::PointUA4f ageMapColorMultiplier; // +0x6C AgeMapColorMultiplier (export tag 28)
    float ageMapScaleXMultiplier;         // +0x7C
    float ageMapScaleYMultiplier;         // +0x80
    float unk84;                          // +0x84
    float unk88;                          // +0x88
    float unk8C;                          // +0x8C
    Math::Vector4f worldAxisAcceleration; // +0x90
    // worldAxisAcceleration as applied: rotated by the owner's orientation when
    // flags1 bit 0x20 is set (ObjectNodeEmitterSprite<PhysicsSpriteParticle>::Update
    // 0x0055388E stores it with movaps)
    union {
        __m128 worldAcceleration; // +0xA0
        struct
        {
            float worldAccelerationX; // +0xA0
            float worldAccelerationY; // +0xA4
            float worldAccelerationZ; // +0xA8
            float worldAccelerationW; // +0xAC
        };
    };
    float restitution;     // +0xB0
    float dynamicFriction; // +0xB4
    float unkB8;           // +0xB8
    float unkBC;           // +0xBC
    Math::Vector4f defaultTangent; // +0xC0, blueprint roll axis (0x0053EEB0)
    Math::Vector4f defaultNormal;  // +0xD0, blueprint up axis (0x0053EEB0)
};
} // namespace GraphicsStructures
