// The original translation unit of the object 0x00586270..0x00586B20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// From src/Rendering/0x00458EB0_SetGraphicsDetailLevel.cpp
// Candidate for 0x00458EB0 SetGraphicsDetailLevel.

// MSVC 8's intrinsic declarations conflict with the Windows SDK prototypes.
#define _interlockedbittestandset msvc8_interlockedbittestandset
#define _interlockedbittestandreset msvc8_interlockedbittestandreset
#include "GraphicsStructures/ClothWindChannel.h"
#include "Math/Vector3f.h"
#include "GraphicsStructures/ClothWind.h"
#include "Graphics/ISceneInstance.h"
#include "Eclipse/IGraphicsInternal.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"

extern Eclipse::IGraphicsInternal *g_graphics;

#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialManager.h"
#include "CClientExoApp.h"
#include "Math/Matrix4x4f.h"
#include "Graphics/IWindInstance.h"
#include "GraphicsStructures/CSpeedTreeWind.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Math/Vector3.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

namespace Renderer
{
namespace ShadowMaps
{
void __cdecl SetEnabled(unsigned char enabled);

void SetDetailLevel(int level);

} // namespace ShadowMaps

void *__cdecl GetViewState();

} // namespace Renderer

extern bool g_lowEndHardwareMode;

extern int g_graphicsDetailLevel;

extern float g_emitterLodDistance0[3];

extern float g_treeLodFactor;

extern float g_creatureShowDistance;

// From src/Rendering/0x00586270_GraphicsStructures_ClothWindChannel_Advance.cpp
// FUNCTION: 0x00586270
void GraphicsStructures::ClothWindChannel::Advance(float dt, float response, float limit)
{
    static const float s_maxTimeStep = 0.05f;
    if (dt > 0.05000000074505806)
    {
        dt = s_maxTimeStep;
    }
    float fVar2 = (this->target - this->value) * (dt * response);
    if (limit != 0.0f)
    {
        if (fabsf(fVar2) > fabsf(this->lastStep))
        {
            if (dt > 0.0f && this->lastDt > 0.0f)
            {
                float q = fVar2 / dt;
                if (q < -limit)
                {
                    q = -limit;
                }
                if (q > limit)
                    q = limit;
                fVar2 = q * dt;
            }
        }
        this->lastStep = fVar2;
        this->lastDt = dt;
    }
    this->value = fVar2 + this->value;
}

// From src/Rendering/0x005863E0_GraphicsStructures_ClothWindChannel_Reset.cpp
// FUNCTION: 0x005863E0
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
            const Vector3 &zero = reinterpret_cast<const Vector3 &>(Vector3f::Zero());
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

// From src/Rendering/0x004D4FF0_TransformPositionInPlace.cpp
// Candidate for 0x004D4FF0 TransformPositionInPlace.

namespace Homogeneous
{
using Math::Vector4f;

}

class PositionedEntity
{
  public:
    char pad0[0x10];
    __declspec(align(16)) Math::Vector4f position;
    void TransformPositionInPlace(float *matrix);
};

// From src/Rendering/0x0053DF30_RandomSignedUnitFloat.cpp
// Candidate for 0x0053DF30 RandomSignedUnitFloat.

extern unsigned int g_randomState; // 0x00C31994

namespace GraphicsStructures
{
extern unsigned int ClothWindRandomSeed;

}

// FUNCTION: 0x00586770
float __fastcall RandomFloatInRange(GraphicsStructures::ClothWind *, float lo, float hi)
{
    GraphicsStructures::ClothWindRandomSeed = GraphicsStructures::ClothWindRandomSeed * 0x343fd + 0x269ec3;
    unsigned int r = (GraphicsStructures::ClothWindRandomSeed >> 0x10) & 0x7fff;
    float f = (float)(int)r * 3.0518509447574615e-05;
    return (hi - lo) * f + lo;
}

namespace GraphicsStructures
{
void __cdecl AddNodeTreeRenderFlags(ObjectNode *node, unsigned int flags);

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

extern const double g_randomScale15;

namespace GraphicsStructures
{
extern unsigned int ClothWindRandomSeed;

}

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

// FUNCTION: 0x00586420
void GraphicsStructures::ClothWind::SetGustStrengthRange(float minimum, float maximum)
{
    gustStrengthMin = minimum;
    gustStrengthMax = maximum;
}

// FUNCTION: 0x00A55D20
void GraphicsStructures::ClothWind::SetGustDurationRange(float minimum, float maximum)
{
    gustDurationMin = minimum;
    gustDurationMax = maximum;
}

// folded in the exe with CreaturePropertyAttribute::SetModifier (0x00795A40)
void GraphicsStructures::ClothWind::SetWorldWindSamplePeriod(float seconds)
{
    worldWindSamplePeriod = seconds;
}

// folded in the exe with Stub::SetFloatPair_0x10 (0x005BDE60)
void GraphicsStructures::ClothWind::SetChannelResponse(float response, float rateLimit)
{
    channelResponse = response;
    channelRateLimit = rateLimit;
}
