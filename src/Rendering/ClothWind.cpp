#include "GraphicsStructures/ClothWind.h"
#include "Graphics/ISceneInstance.h"
#include "Eclipse/IGraphicsInternal.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "GraphicsStructures/ClothWindChannel.h" // verified class header (tools/adopt.py)
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"

extern Eclipse::IGraphicsInternal *g_graphics;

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
    if (scaleStrengthByWorldWind)
    {
        this->currentStrength = strength * this->worldWindStrength;
    }
}

// From
// src/Rendering/0x00586440_GraphicsStructures_ClothWind_SetGustIntervalRange.cpp
// FUNCTION: 0x00586440
void GraphicsStructures::ClothWind::SetGustIntervalRange(float minimum, float maximum)
{
    gustIntervalMin = minimum;
    gustIntervalMax = maximum;
}

// From
// src/Rendering/0x00586460_GraphicsStructures_ClothWind_SetScaleStrengthByWorldWind.cpp
// FUNCTION: 0x00586460
void GraphicsStructures::ClothWind::SetScaleStrengthByWorldWind(bool enabled)
{
    scaleStrengthByWorldWind = enabled;
}

// From
// src/Rendering/0x00586470_GraphicsStructures_ClothWind_SetUseWorldWindDirection.cpp
// FUNCTION: 0x00586470
void GraphicsStructures::ClothWind::SetUseWorldWindDirection(bool enabled)
{
    useWorldWindDirection = enabled;
}

// From
// src/Rendering/0x00586480_GraphicsStructures_ClothWind_SetUseWorldWindParameters.cpp
// FUNCTION: 0x00586480
void GraphicsStructures::ClothWind::SetUseWorldWindParameters(bool enabled)
{
    this->useWorldWindParameters = enabled;
}

// From src/Rendering/0x00586490_GraphicsStructures_ClothWind_ReleaseSampler.cpp
// FUNCTION: 0x00586490
void GraphicsStructures::ClothWind::ReleaseSampler()
{
    if (worldWindSampler != 0)
    {
        Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
        if (scene != 0)
        {
            Graphics::IWindWorld *world = scene->speedTreeWorld;
            if (world != 0)
            {
                world->DestroyWindProxy(worldWindSampler);
            }
        }
        worldWindSampler = 0;
    }
}

// From src/Rendering/0x005864E0_GraphicsStructures_ClothWind_Reset.cpp
// FUNCTION: 0x005864E0
void GraphicsStructures::ClothWind::Reset()
{
    *(volatile bool *)&gusting = false;
    worldWindStrength = 0.0f;
    currentStrength = *(volatile float *)&strength;
    gustStrength = 0.0f;
    gustTimer = 0.0f;
    __declspec(align(16)) struct
    {
        float x, y, z, w;
    } tmp;
    tmp.x = 0.0f;
    tmp.y = 0.0f;
    tmp.z = 0.0f;
    gustDirectionOffset.v = *(__m128 *)&tmp;
    *(volatile float *)&worldWindTimer = 0.0f;
    channels[0].Reset(*(volatile float *)&currentStrength);
    channels[1].Reset(direction.x);
    channels[2].Reset(direction.y);
    channels[3].Reset(direction.z);
}

// FUNCTION: 0x00586570
void GraphicsStructures::ClothWind::SetDirection(float *direction)
{
    this->direction.v = *(__m128 *)direction;
}

// FUNCTION: 0x00586590
void GraphicsStructures::ClothWind::SetGustDirectionChange(float change, float *axisRatio)
{
    gustDirectionChange = change;
    gustAxisRatio.v = *(__m128 *)axisRatio;
}

// FUNCTION: 0x005865B0
float *GraphicsStructures::ClothWind::GetWindVector(float *out)
{
    out[0] = channels[1].value * channels[0].value;
    out[1] = channels[2].value * channels[0].value;
    out[2] = channels[3].value * channels[0].value;
    return out;
}

__declspec(noinline) Math::VectorUA4f::VectorUA4f()
{
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    w = 0.0f;
}

// FUNCTION: 0x005867C0
GraphicsStructures::ClothWind::ClothWind()
    : direction(0.0f, 0.0f, 0.0f), channelResponse(0.0f), channelRateLimit(0.0f), strength(0.0f), gustStrengthMin(0.0f),
      gustStrengthMax(0.0f), gustDurationMin(0.0f), gustDurationMax(0.0f), gustIntervalMin(0.0f), gustIntervalMax(0.0f),
      gustDirectionChange(0.0f), gustAxisRatio(0.0f, 0.0f, 0.0f)
{
    useWorldWindParameters = true;
    useWorldWindDirection = true;
    scaleStrengthByWorldWind = true;
    worldWindSamplePeriod = 1.0f;
    worldWindTimer = 0.0f;
    gustDirectionOffset.x = 0.0f;
    gustDirectionOffset.y = 0.0f;
    gustDirectionOffset.z = 0.0f;
    reinterpret_cast<Math::VectorUA4f &>(channels[0]).Math::VectorUA4f::VectorUA4f();
    reinterpret_cast<Math::VectorUA4f &>(channels[1]).Math::VectorUA4f::VectorUA4f();
    reinterpret_cast<Math::VectorUA4f &>(channels[2]).Math::VectorUA4f::VectorUA4f();
    reinterpret_cast<Math::VectorUA4f &>(channels[3]).Math::VectorUA4f::VectorUA4f();
    worldWindSampler = 0;
    Reset();
}
