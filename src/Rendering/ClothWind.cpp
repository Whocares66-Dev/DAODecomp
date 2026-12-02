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

struct ClothZeroQuad
{
    float x, y, z, w;
    __declspec(noinline) ClothZeroQuad();
};
__declspec(noinline) ClothZeroQuad::ClothZeroQuad()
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
    reinterpret_cast<ClothZeroQuad &>(channels[0]).ClothZeroQuad::ClothZeroQuad();
    reinterpret_cast<ClothZeroQuad &>(channels[1]).ClothZeroQuad::ClothZeroQuad();
    reinterpret_cast<ClothZeroQuad &>(channels[2]).ClothZeroQuad::ClothZeroQuad();
    reinterpret_cast<ClothZeroQuad &>(channels[3]).ClothZeroQuad::ClothZeroQuad();
    worldWindSampler = 0;
    Reset();
}

#include "Graphics/IWindInstance.h"
#include "GraphicsStructures/CSpeedTreeWind.h"

// FUNCTION: 0x005865F0
void GraphicsStructures::ClothWind::SampleWorldWind(void *position)
{
    if (worldWindSampler == 0)
    {
        Graphics::ISceneInstance *owner = g_graphics->GetCurrentScene();
        Graphics::IWindWorld *factory = owner->speedTreeWorld;
        if (factory == 0)
        {
            return;
        }
        worldWindSampler = static_cast<Graphics::IWindProxy *>(factory->CreateWindProxy(position));
    }
    worldWindSampler->SetPosition(position);
    Graphics::IWindInstance *state = worldWindSampler->GetWindInstance();
    if (state != 0)
    {
        if (useWorldWindParameters)
        {
            const CSpeedTreeWind::ClothParameters *params =
                static_cast<const CSpeedTreeWind::ClothParameters *>(state->GetOwnerParameters());
            const float *p = params->values;
            channelResponse = p[0];
            channelRateLimit = p[1];
            strength = p[2];
            gustStrengthMin = p[3];
            gustStrengthMax = p[4];
            gustDurationMin = p[5];
            gustDurationMax = p[6];
            gustIntervalMin = p[7];
            gustIntervalMax = p[8];
            gustDirectionChange = p[9];
            gustAxisRatio.v = *reinterpret_cast<const __m128 *>(&params->direction);
        }
        if (useWorldWindDirection)
        {
            Math::Vector4f wind;
            const Vector3 &zero = Vector3::Zero();
            wind.x = zero.x;
            wind.y = zero.y;
            wind.z = zero.z;
            worldWindStrength = state->GetStrength();
            state->GetSmoothedOscillationValues(&wind.x);
            *(__m128 *)&direction = _mm_add_ps(*(__m128 *)&gustDirectionOffset, *(__m128 *)&wind);
            __declspec(align(16)) Math::Vector4f out;
            Vector3 *n =
                Vector3::Normalized(reinterpret_cast<Vector3 *>(&out), reinterpret_cast<const Vector3 *>(&direction));
            direction.v = *reinterpret_cast<const __m128 *>(n);
            channels[1].target = direction.x;
            channels[2].target = direction.y;
            channels[3].target = direction.z;
        }
        if (scaleStrengthByWorldWind)
        {
            currentStrength = worldWindStrength * strength;
        }
    }
}

#include "Math/Vector3.h"

extern const double g_randomScale15;
namespace GraphicsStructures
{
extern unsigned int ClothWindRandomSeed;
}

float __fastcall RandomFloatInRange(GraphicsStructures::ClothWind *wind, float lo, float hi);

static __forceinline unsigned int NextWindSeed(unsigned int seed)
{
    return seed * 0x343FDU + 0x269EC3U;
}

static __forceinline float SignedWindSample(unsigned int seed)
{
    const int sample = static_cast<int>((seed >> 16) & 0x7fff);
    return static_cast<float>(static_cast<float>(sample) * g_randomScale15 - 1.0);
}

static __forceinline void SetXYZ(Math::Vector4f &v, float x, float y, float z)
{
    v.x = x;
    v.y = y;
    v.z = z;
}

// FUNCTION: 0x00586850
void GraphicsStructures::ClothWind::Update(float dt, const Vector3 *position)
{
    gustTimer -= dt;
    if (useWorldWindDirection || scaleStrengthByWorldWind || useWorldWindParameters)
    {
        worldWindTimer -= dt;
        if (worldWindTimer < 0.0f)
        {
            SampleWorldWind(const_cast<Vector3 *>(position));
            worldWindTimer = worldWindSamplePeriod;
        }
    }

    if (gustTimer < 0.0f)
    {
        if (gusting)
        {
            gustStrength = 0.0f;
            channels[1].target = direction.x;
            channels[2].target = direction.y;
            channels[3].target = direction.z;
            SetXYZ(gustDirectionOffset, 0.0f, 0.0f, 0.0f);
            gustTimer = RandomFloatInRange(this, gustIntervalMin, gustIntervalMax);
        }
        else
        {
            ClothWind *__restrict wind = this;
            wind->gustStrength = RandomFloatInRange(wind, wind->gustStrengthMin, wind->gustStrengthMax);
            wind->gustTimer = RandomFloatInRange(wind, wind->gustDurationMin, wind->gustDurationMax);

            const unsigned int seedZ = NextWindSeed(ClothWindRandomSeed);
            const unsigned int seedY = NextWindSeed(seedZ);
            const unsigned int seedX = NextWindSeed(seedY);
            ClothWindRandomSeed = seedX;
            SetXYZ(wind->gustDirectionOffset, SignedWindSample(seedX) * wind->gustAxisRatio.x,
                   SignedWindSample(seedY) * wind->gustAxisRatio.y, SignedWindSample(seedZ) * wind->gustAxisRatio.z);

            Math::Vector4f targetDirection;
            _mm_store_ps(&wind->gustDirectionOffset.x,
                         Vector3::Normalized(&targetDirection, &wind->gustDirectionOffset)->v);
            const float scale = wind->gustDirectionChange;
            SetXYZ(targetDirection, scale, scale, scale);
            _mm_store_ps(&wind->gustDirectionOffset.x, _mm_mul_ps(wind->gustDirectionOffset.v, targetDirection.v));
            targetDirection.v = _mm_add_ps(_mm_load_ps(&wind->gustDirectionOffset.x), wind->direction.v);
            Math::Vector4f normalized;
            targetDirection.v = Vector3::Normalized(&normalized, &targetDirection)->v;
            wind->channels[1].target = targetDirection.x;
            wind->channels[2].target = targetDirection.y;
            wind->channels[3].target = targetDirection.z;
        }
        gusting = !gusting;
    }

    channels[0].target = gustStrength + currentStrength;
    channels[0].Advance(dt, channelResponse, channelRateLimit);
    channels[1].Advance(dt, channelResponse, channelRateLimit);
    channels[2].Advance(dt, channelResponse, channelRateLimit);
    channels[3].Advance(dt, channelResponse, channelRateLimit);
}
