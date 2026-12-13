#pragma once
// GraphicsStructures::EmitterParameters: the 0xE0-byte block at
// ObjectNodeEmitter+0x330, the emitter's live copy of its blueprint parameters
// (LoadLiveParametersFromBlueprint 0x0053EEB0 fills it; GetExportValue
// 0x0053DAD0 exports the addresses of its dwords). Constructor 0x0053E280
// zeroes it and sets targetRadius to -1.0. GetExportValueId (0x0055D770) maps
// the named export tags to the fields returned by GetExportValue.
#include "GraphicsStructures/EmitterFlags.h"
#include "Math/PointUA4f.h"
#include "Math/Vector4f.h"
namespace GraphicsStructures
{
class EmitterParameters
{
  public:
    EmitterParameters();                   // 0x0053E280
    EmitterFlags options;                  // +0x00
    int orientationMode;                   // +0x4
    int alignmentMode;                     // +0x8
    float birthrate;                       // +0xC
    float birthrateRange;                  // +0x10
    float life;                            // +0x14
    float lifeRange;                       // +0x18
    float initialSpeed;                    // +0x1C
    float initialSpeedRange;               // +0x20
    float acceleration;                    // +0x24
    float gravityMultiplier;               // +0x28
    float initialRotationSpeed;            // +0x2C
    float initialRotationSpeedRange;       // +0x30
    float rotationalAcceleration;          // +0x34
    float scaleRange;                      // +0x38
    float spawnSpreadX;                    // +0x3C
    float spawnSpreadY;                    // +0x40
    float movementSpreadX;                 // +0x44
    float movementSpreadY;                 // +0x48
    float invMovementSpreadUpdateDelay;    // +0x4C
    Math::Vector4f targetPosition;         // +0x50, target node world translation (0x00542440)
    float targetAttraction;                // +0x60
    float targetRadius;                    // +0x64
    float spawnAccumulator;                // +0x68 time/distance not yet spent on births (ObjectNodeEmitter update)
    Math::PointUA4f ageMapColorMultiplier; // +0x6C AgeMapColorMultiplier (export tag 28)
    float ageMapScaleXMultiplier;          // +0x7C
    float ageMapScaleYMultiplier;          // +0x80
    float unk84;                           // +0x84
    float unk88;                           // +0x88
    float unk8C;                           // +0x8C
    Math::Vector4f worldAxisAcceleration;  // +0x90
    // Rotated by the owner when options.objectSpaceAcceleration is set (0x0055388E).
    Math::Vector4f worldAcceleration; // +0xA0
    float restitution;                // +0xB0
    float dynamicFriction;            // +0xB4
    float unkB8;                      // +0xB8
    float unkBC;                      // +0xBC
    Math::Vector4f defaultTangent;    // +0xC0, blueprint roll axis (0x0053EEB0)
    Math::Vector4f defaultNormal;     // +0xD0, blueprint up axis (0x0053EEB0)
};
} // namespace GraphicsStructures
