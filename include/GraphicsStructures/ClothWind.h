#pragma once
// GraphicsStructures::ClothWind: the wind a cloth object blows in (gusts on top
// of a base strength, optionally scaled by the world's wind sampled through a
// sampler). 0xD0 bytes, 16-aligned (its Vector4f members); no virtuals.
#include <stddef.h>
#include "Math/Vector4f.h"
#include "GraphicsStructures/ClothWindChannel.h"

struct Vector3;

namespace Graphics
{
class IWindProxy;
}

namespace GraphicsStructures
{
class ClothWind
{
  public:
    ClothWind(); // 0x005867C0
    ~ClothWind()
    {
        ReleaseSampler();
    } // inline: ObjectNodeCloth's destructor calls ReleaseSampler through it
    float *GetWindVector(float *out);                            // 0x005865B0
    void ReleaseSampler();                                       // 0x00586490
    void Update(float deltaTime, const Vector3 *position);       // 0x00586850
    void Reset();                                                // 0x005864E0
    void SampleWorldWind(float *position);                        // 0x005865F0
    void SetDirection(float *direction);                         // 0x00586570
    void SetGustDirectionChange(float change, float *axisRatio); // 0x00586590
    void SetGustIntervalRange(float minimum, float maximum);     // 0x00586440
    void SetScaleStrengthByWorldWind(bool enabled);              // 0x00586460
    void SetStrength(float strength);                            // 0x00586400
    void SetUseWorldWindDirection(bool enabled);                 // 0x00586470
    void SetUseWorldWindParameters(bool enabled);                // 0x00586480

    // These setters share out-of-line code with identical setters in other classes.
    void SetChannelResponse(float response, float rateLimit); // 0x005BDE60
    void SetGustStrengthRange(float minimum, float maximum);  // 0x00586420
    void SetGustDurationRange(float minimum, float maximum);  // 0x00A55D20
    void SetWorldWindSamplePeriod(float seconds);             // 0x00795A40

    Math::Vector4f direction;               // +0x0
    float channelResponse;                  // +0x10
    float channelRateLimit;                 // +0x14
    float strength;                         // +0x18
    float gustStrengthMin;                  // +0x1C
    float gustStrengthMax;                  // +0x20
    float gustDurationMin;                  // +0x24
    float gustDurationMax;                  // +0x28
    float gustIntervalMin;                  // +0x2C
    float gustIntervalMax;                  // +0x30
    float gustDirectionChange;              // +0x34
    char pad_0038[0x8];                     // +0x38
    Math::Vector4f gustAxisRatio;           // +0x40
    bool useWorldWindParameters;            // +0x50
    bool useWorldWindDirection;             // +0x51
    bool scaleStrengthByWorldWind;          // +0x52
    char pad_0053[0x1];                     // +0x53
    float worldWindSamplePeriod;            // +0x54
    float worldWindStrength;                // +0x58
    float worldWindTimer;                   // +0x5C
    float currentStrength;                  // +0x60
    float gustStrength;                     // +0x64
    float gustTimer;                        // +0x68
    bool gusting;                           // +0x6C
    char pad_006D[0x3];                     // +0x6D
    Math::Vector4f gustDirectionOffset;     // +0x70
    ClothWindChannel strengthChannel;       // +0x80
    ClothWindChannel directionXChannel;     // +0x90
    ClothWindChannel directionYChannel;     // +0xA0
    ClothWindChannel directionZChannel;     // +0xB0
    Graphics::IWindProxy *worldWindSampler; // +0xC0
    char pad_00C4[0xC];                     // +0xC4
};
typedef char ClothWind_off_direction[offsetof(ClothWind, direction) == 0x0 ? 1 : -1];
typedef char ClothWind_off_gustDirectionChange[offsetof(ClothWind, gustDirectionChange) == 0x34 ? 1 : -1];
typedef char ClothWind_off_gustAxisRatio[offsetof(ClothWind, gustAxisRatio) == 0x40 ? 1 : -1];
typedef char ClothWind_off_useWorldWindParameters[offsetof(ClothWind, useWorldWindParameters) == 0x50 ? 1 : -1];
typedef char ClothWind_off_gusting[offsetof(ClothWind, gusting) == 0x6C ? 1 : -1];
typedef char ClothWind_off_gustDirectionOffset[offsetof(ClothWind, gustDirectionOffset) == 0x70 ? 1 : -1];
typedef char ClothWind_off_channels[offsetof(ClothWind, strengthChannel) == 0x80 ? 1 : -1];
typedef char ClothWind_off_worldWindSampler[offsetof(ClothWind, worldWindSampler) == 0xC0 ? 1 : -1];
typedef char ClothWind_size[sizeof(ClothWind) == 0xD0 ? 1 : -1];
} // namespace GraphicsStructures
