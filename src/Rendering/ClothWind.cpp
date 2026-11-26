#include "GraphicsStructures/ClothWind.h"
#include "Graphics.h"  // verified class header (tools/adopt.py)
#include "Eclipse/IGraphicsInternal.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "GraphicsStructures/ClothWindChannel.h"  // verified class header (tools/adopt.py)
#include "Math/Vector4f.h"

class WindSamplerOwner {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void ReleaseSampler(void* sampler);
};

class GraphicsDevice {
public:
    char pad0[0x80];
    WindSamplerOwner* samplerOwner;
};

extern Eclipse::IGraphicsInternal* g_graphics;

void GraphicsStructures::ClothWindChannel::Reset(float value)
{
    this->value = value;
    this->target = value;
    this->lastStep = 0.0f;
    this->lastDt = 0.0f;
}


// From src/Rendering/0x00586400_GraphicsStructures_ClothWind_SetStrength.cpp
// FUNCTION: 0x00586400
void GraphicsStructures::ClothWind::SetStrength(float strength)
{
    this->strength = strength;
    this->currentStrength = strength;
    if (scaleStrengthByWorldWind) {
        this->currentStrength = strength * this->worldWindStrength;
    }
}

// From src/Rendering/0x00586440_GraphicsStructures_ClothWind_SetGustIntervalRange.cpp
// FUNCTION: 0x00586440
void GraphicsStructures::ClothWind::SetGustIntervalRange(float minimum, float maximum)
{
    gustIntervalMin = minimum;
    gustIntervalMax = maximum;
}

// From src/Rendering/0x00586460_GraphicsStructures_ClothWind_SetScaleStrengthByWorldWind.cpp
// FUNCTION: 0x00586460
void GraphicsStructures::ClothWind::SetScaleStrengthByWorldWind(bool enabled)
{
    scaleStrengthByWorldWind = enabled;
}

// From src/Rendering/0x00586470_GraphicsStructures_ClothWind_SetUseWorldWindDirection.cpp
// FUNCTION: 0x00586470
void GraphicsStructures::ClothWind::SetUseWorldWindDirection(bool enabled)
{
    useWorldWindDirection = enabled;
}

// From src/Rendering/0x00586480_GraphicsStructures_ClothWind_SetUseWorldWindParameters.cpp
// FUNCTION: 0x00586480
void GraphicsStructures::ClothWind::SetUseWorldWindParameters(bool enabled)
{
    this->useWorldWindParameters = enabled;
}

// From src/Rendering/0x00586490_GraphicsStructures_ClothWind_ReleaseSampler.cpp
// FUNCTION: 0x00586490
void GraphicsStructures::ClothWind::ReleaseSampler()
{
    if (worldWindSampler != 0) {
        GraphicsDevice* dev = (GraphicsDevice*)g_graphics->GetCurrentScene();
        if (dev != 0) {
            WindSamplerOwner* owner = dev->samplerOwner;
            if (owner != 0) {
                owner->ReleaseSampler(worldWindSampler);
            }
        }
        worldWindSampler = 0;
    }
}

// From src/Rendering/0x005864E0_GraphicsStructures_ClothWind_Reset.cpp
// FUNCTION: 0x005864E0
void GraphicsStructures::ClothWind::Reset()
{
    *(volatile bool*)&gusting = false;
    worldWindStrength = 0.0f;
    currentStrength = *(volatile float*)&strength;
    gustStrength = 0.0f;
    gustTimer = 0.0f;
    __declspec(align(16)) struct { float x, y, z, w; } tmp;
    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    gustDirectionOffset.v = *(__m128*)&tmp;
    *(volatile float*)&worldWindTimer = 0.0f;
    channels[0].Reset(*(volatile float*)&currentStrength);
    channels[1].Reset(direction.x);
    channels[2].Reset(direction.y);
    channels[3].Reset(direction.z);
}
