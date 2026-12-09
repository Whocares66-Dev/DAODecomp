#pragma once
// Drafted by tools/gen_headers.py for GraphicsStructures::ClothDescription:
// verify and fix; every line is from what matched files prove. sizeof 0x110
// (push 0x110 before ctor 0x0058E460 at 0x00591930), 0 virtual slots own, 0
// overrides.
#include "ECBase/ECString.h"
#include "Math/Vector4f.h"
#include "ECBase/ECDynArray.h"
#include <vector>
#include <stddef.h>
#include "GraphicsStructures/ClothAttachment.h"
template <> ECBase::ECDynArray<GraphicsStructures::ClothAttachment>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<GraphicsStructures::ClothAttachment>::~ECDynArray()
{
}
namespace Physics
{
class MemoryStream;
}

namespace GraphicsStructures
{
class ClothDescription
{
  public:
    ClothDescription();  // 0x0058E460
    ~ClothDescription(); // 0x005B3980

    Math::Vector4f unk00;                            // +0x0 (the constructor sets x, y, z)
    Math::Vector4f unk10;                            // +0x10 (0, 0, 0, 1)
    float thickness;                                 // +0x20
    float density;                                   // +0x24
    float bendingStiffness;                          // +0x28
    float stretchingStiffness;                       // +0x2C
    float dampingCoefficient;                        // +0x30
    float friction;                                  // +0x34
    float pressure;                                  // +0x38
    float tearFactor;                                // +0x3C
    float collisionResponseCoefficient;              // +0x40
    float attachmentResponseCoefficient;             // +0x44
    float attachmentTearFactor;                      // +0x48
    int solverIterations;                            // +0x4C
    Math::Vector4f externalAcceleration;             // +0x50
    float wakeUpCounter;                             // +0x60
    float sleepLinearVelocity;                       // +0x64
    int collisionGroup;                              // +0x68
    int groupsMaskBits;                              // +0x6C
    int flags;                                       // +0x70
    int unk74;                                       // +0x74
    bool windEnabled;                                // +0x78
    char pad_0079[0x3];                              // +0x79 nothing proves a field here
    int windSpace;                                   // +0x7C
    Math::Vector4f windDirection;                    // +0x80
    float windChannelResponse;                       // +0x90
    float windChannelRateLimit;                      // +0x94
    float windStrength;                              // +0x98
    float gustStrengthMin;                           // +0x9C
    float gustStrengthMax;                           // +0xA0
    float gustDurationMin;                           // +0xA4
    float gustDurationMax;                           // +0xA8
    float gustIntervalMin;                           // +0xAC
    float gustIntervalMax;                           // +0xB0
    float gustDirectionChange;                       // +0xB4
    int gapB8[2];                                    // +0xB8
    Math::Vector4f gustAxisRatio;                    // +0xC0
    float worldWindSamplePeriod;                     // +0xD0
    bool scaleStrengthByWorldWind;                   // +0xD4
    bool useWorldWindDirection;                      // +0xD5
    bool useWorldWindParameters;                     // +0xD6
    char pad_00D7[0x1];                              // +0xD7 nothing proves a field here
    ECBase::ECDynArray<ClothAttachment> attachments; // +0xD8
    Physics::MemoryStream *clothMeshStream;          // +0xE8
    ECBase::ECString unkEC;                          // +0xEC
    char pad_0108[8];                                // +0x108 no instruction in the constructor, destructor or
                                                     // the reader (0x00591850..0x00592D90) touches it; the
                                                     // allocation is 0x110 (unproven extent)
};
} // namespace GraphicsStructures
