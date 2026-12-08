#pragma once
// Drafted by tools/gen_headers.py for GraphicsStructures::ClothDescription:
// verify and fix; every line is from what matched files prove. sizeof 0x110
// (push 0x110 before ctor 0x0058E460 at 0x00591930), 0 virtual slots own, 0
// overrides.
#include "ECBase/ECString.h"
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
    __forceinline void SetDefaults();
    ClothDescription();  // 0x0058E460
    ~ClothDescription(); // 0x005B3980

    float unk00;                                     // +0x0
    float unk04;                                     // +0x4
    float unk08;                                     // +0x8
    int gap0c;                                       // +0xC
    float unk10;                                     // +0x10
    float unk14;                                     // +0x14
    float unk18;                                     // +0x18
    float unk1c;                                     // +0x1C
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
    volatile int solverIterations;                   // +0x4C
    float externalAccelerationX;                     // +0x50
    float externalAccelerationY;                     // +0x54
    float externalAccelerationZ;                     // +0x58
    int gap5c;                                       // +0x5C
    float wakeUpCounter;                             // +0x60
    float sleepLinearVelocity;                       // +0x64
    volatile int collisionGroup;                     // +0x68
    volatile int groupsMaskBits;                     // +0x6C
    volatile int flags;                              // +0x70
    volatile int unk74;                              // +0x74
    volatile bool windEnabled;                       // +0x78
    char pad_0079[0x3];                              // +0x79 nothing proves a field here
    volatile int windSpace;                          // +0x7C
    volatile float windDirectionX;                   // +0x80
    float windDirectionY;                            // +0x84
    float windDirectionZ;                            // +0x88
    int gap8c;                                       // +0x8C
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
    float gustAxisRatioX;                            // +0xC0
    float gustAxisRatioY;                            // +0xC4
    float gustAxisRatioZ;                            // +0xC8
    int gapCC;                                       // +0xCC
    float worldWindSamplePeriod;                     // +0xD0
    volatile bool scaleStrengthByWorldWind;          // +0xD4
    volatile bool useWorldWindDirection;             // +0xD5
    volatile bool useWorldWindParameters;            // +0xD6
    char pad_00D7[0x1];                              // +0xD7 nothing proves a field here
    ECBase::ECDynArray<ClothAttachment> attachments; // +0xD8
    Physics::MemoryStream *clothMeshStream;          // +0xE8
    ECBase::ECString unkEC;                          // +0xEC
    char pad_0108[8];                                // +0x108 no instruction in the constructor, destructor or
                                                     // the reader (0x00591850..0x00592D90) touches it; the
                                                     // allocation is 0x110 (unproven extent)
};
} // namespace GraphicsStructures
