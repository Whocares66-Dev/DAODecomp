// The original translation unit of the object 0x0046A430..0x0046C4F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/LightSlot.h"
#include "Renderer/LightState.h"

// From src/Rendering/0x0046A430_Renderer_LightSlot_SetFadeState.cpp

#include "Math/Float4.h"
#include "GraphicsStructures/ExportValue.h"
#include <stdlib.h>
#include <math.h>
#include "GraphicsStructures/ObjectNodeLight.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "TexManager/TextureManager.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>

extern Eclipse::IGraphicsInternal *g_graphics;

ECBase::ECString g_defaultBlackCubemapName(L"default_blackcubemap");

extern unsigned char g_gameRenderingEnabled;

unsigned int g_materialApplyGeneration;

// whether a slot holds a light (an inline test of the pointer's target)
static __forceinline bool IsSet(const General::SafePointer<Renderer::ObjectNodeLightReference> &light)
{
    return light.target != 0;
}

// a light's colour as ObjectNodeLight::Color (0x0053CD90) writes it
struct LightColour
{
    float r, g, b, w;
};

static __forceinline void CopyMatrixRows(void *dst, const void *src)
{
    __m128 *d = (__m128 *)dst;
    const __m128 *s = (const __m128 *)src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static __forceinline void CopyIrradianceBlock(__m128 *d, const __m128 *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static __forceinline void SetVector(Math::Vector4f &v, float x, float y, float z, float w)
{
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
}

static __forceinline void AddVector(Math::Vector4f &v, float x, float y)
{
    v.x += x;
    v.y = y + v.y;
}

static __forceinline Math::Vector4f *LightRegister(Math::Vector4f *const &base, int index)
{
    return base + index;
}

namespace std
{
template __declspec(noinline) void vector<Math::Float4>::resize(unsigned int);

}

ECBase::ECDynArray<Math::Float4> g_lightStateVec4Array13(0), g_lightStateVec4Array14(0);

namespace
{
typedef Renderer::LightStateOwner StdLayoutClass0;

typedef char StdOffset0_dynamicGroup[offsetof(StdLayoutClass0, dynamicGroup) == 0x0 ? 1 : -1];

typedef char StdOffset0_staticGroup[offsetof(StdLayoutClass0, staticGroup) == 0x10 ? 1 : -1];

typedef char StdOffset0_probeGroup[offsetof(StdLayoutClass0, probeGroup) == 0x20 ? 1 : -1];

typedef char StdOffset0_ambientGroup[offsetof(StdLayoutClass0, ambientGroup) == 0x30 ? 1 : -1];

typedef char StdOffset0_lightParams[offsetof(StdLayoutClass0, lightParams) == 0x40 ? 1 : -1];

typedef char StdOffset0_filledGeneration[offsetof(StdLayoutClass0, filledGeneration) == 0x1FC ? 1 : -1];

typedef char StdOffset0_sunShare[offsetof(StdLayoutClass0, sunShare) == 0x200 ? 1 : -1];

typedef char StdOffset0_unk204[offsetof(StdLayoutClass0, unk204) == 0x204 ? 1 : -1];

typedef char StdOffset0_unk208[offsetof(StdLayoutClass0, unk208) == 0x208 ? 1 : -1];

typedef char StdOffset0_pad20c[offsetof(StdLayoutClass0, pad20c) == 0x20C ? 1 : -1];

typedef char StdOffset0_lightsStamp[offsetof(StdLayoutClass0, lightsStamp) == 0x210 ? 1 : -1];

typedef char StdOffset0_layoutStamp[offsetof(StdLayoutClass0, layoutStamp) == 0x214 ? 1 : -1];

typedef char StdOffset0_frameStamp[offsetof(StdLayoutClass0, frameStamp) == 0x218 ? 1 : -1];

typedef char StdOffset0_useOwnerBounds[offsetof(StdLayoutClass0, useOwnerBounds) == 0x21C ? 1 : -1];

} // namespace

#include "Renderer/LightGroup.h"
#include "Renderer/LightList.h"
#include <vector>

template <>
inline __declspec(noinline) Renderer::ObjectNodeLightReference *General::SafePointer<
    Renderer::ObjectNodeLightReference>::Get()
{
    return target;
}

namespace Renderer
{
struct LightSlotLess
{
    bool operator()(LightSlot *left, LightSlot *right) const
    {
        return LightList::LightBefore(reinterpret_cast<void *>(left->light.Get()->node),
                                      reinterpret_cast<void *>(right->light.Get()->node));
    }
};

} // namespace Renderer

extern "C" void __cdecl _invalid_parameter_noinfo(void);

Renderer::LightSlot *g_defaultLightSlot;

namespace Renderer
{
// FUNCTION: 0x0046A430
void LightSlot::SetFadeState(int state)
{
    if ((fadeState == 3 && state == 1) || (fadeState == 1 && state == 3))
    {
        fadeState = state;
        fadeSeconds = 0.25 - fadeSeconds;
        return;
    }
    fadeState = state;
    fadeSeconds = 0.0f;
}

// FUNCTION: 0x0046A470
float LightSlot::Weight()
{
    switch (fadeState)
    {
    case 1: {
        double v = fadeSeconds * LightState::s_fadeRate;
        double r;
        if (v < 1.0)
        {
            r = v;
        }
        else
        {
            r = 1.0;
        }
        return (float)r;
    }
    case 2:
        return 1.0f;
    case 3: {
        double v = fadeSeconds * LightState::s_fadeRate;
        if (!(v < 1.0))
        {
            v = 1.0;
        }
        return (float)(1.0 - v);
    }
    }
    return 0.0f;
}

} // namespace Renderer

// From src/Rendering/0x0046A4E0_Renderer_LightState_Reset.cpp
// FUNCTION: 0x0046A4E0
void Renderer::LightState::Reset(int value)
{
    unk208 = value;
    _ReadWriteBarrier();
    dynamicRegisters = 2;
    staticRegisters = 3;
    switch (value)
    {
    case 1:
        memset(lightParams, 0, 0xd0);
        break;
    default:
        memset(lightParams, 0, 0xd0);
        break;
    }
}

// From src/Rendering/0x0046A520_Renderer_LightState_EaseSun.cpp
// FUNCTION: 0x0046A520
void Renderer::LightState::EaseSun(float target, char snap)
{
    if (target == sunShare)
    {
        return;
    }
    if (snap == 0)
    {
        float diff = target - sunShare;
        float step = g_graphics->frameSeconds * s_fadeRate;
        float m = ((float)fabs(diff) < step) ? (float)fabs(diff) : step;
        float sign;
        if (diff < 0.0f)
        {
            sign = -1.0f;
        }
        else
        {
            sign = 1.0f;
        }
        float delta = sign * m;
        sunShare = sunShare + delta;
    }
    else
    {
        sunShare = target;
    }
}

namespace Renderer
{
// FUNCTION: 0x0046AC30
LightSlot::~LightSlot()
{
    fadeSeconds = 0.0f;
    fadeState = 0;
    chosen = false;
    // light releases its reference through its destructor.
}

} // namespace Renderer

// FUNCTION: 0x0046AD40
void Renderer::LightGroup::RemoveSlot(unsigned int index)
{
    LightSlot *slot;
    LightSlot **entry;
    if (index < slots.InlineSize())
        entry = &slots.ElementAt(index);
    else
        entry = &g_defaultLightSlot;
    slot = *entry;
    delete slot;
    slots.RemoveAt(index);
}

// From src/Rendering/0x0046AD90_Renderer_LightGroup_AdvanceFades.cpp
// FUNCTION: 0x0046AD90
int Renderer::LightGroup::AdvanceFades(unsigned char force)
{
    static const float s_fadeOutSeconds = 0.25f;
    if (size() == 0)
        return 0;
    int removed = 0;
    int i = (int)size() - 1;
    while (i >= 0)
    {
        LightSlot **p;
        if ((unsigned int)i < size())
            p = (LightSlot **)&(*this)[i];
        else
            p = &g_defaultLightSlot;
        LightSlot *slot = *p;
        if (slot->light.target == 0)
        {
            RemoveSlot((unsigned int)i);
        }
        else
        {
            int st = slot->fadeState;
            if (st != 2)
            {
                float f = g_graphics->frameSeconds + slot->fadeSeconds;
                slot->fadeSeconds = f;

                if (force != 0 || f > s_fadeOutSeconds)
                {
                    if (st == 1)
                    {
                        slot->fadeState = 2;
                        slot->fadeSeconds = 0.0f;
                    }
                    else if (st == 3)
                    {
                        RemoveSlot((unsigned int)i);
                        removed = removed + 1;
                    }
                }
            }
        }
        i = i - 1;
    }
    return removed;
}

// FUNCTION: 0x0046AE60
void Renderer::LightGroup::Sort()
{
    std::sort(slots.begin(), slots.end(), LightSlotLess());
}

// FUNCTION: 0x0046AEB0
void Renderer::LightGroup::Clear(unsigned char freeStorage)
{
    unsigned int count = (unsigned int)slots.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        LightSlot *slot = slots.ElementAt(i);
        delete slot;
    }
    if (freeStorage != 0)
    {
        slots.clear();
        std::vector<LightSlot *>().swap(slots);
    }
    else
    {
        slots.resize(0, 0);
    }
}

// FUNCTION: 0x0046AFD0
Renderer::LightGroup::LightGroup() : slots(0)
{
}

// From src/Rendering/0x0046AFE0_Renderer_LightGroup_ClearKeepStorage.cpp
// FUNCTION: 0x0046AFE0
void Renderer::LightGroup::ClearKeepStorage()
{
    Clear(0);
}

// From src/Rendering/0x0046AFF0_Renderer_LightGroup_LightGroup.cpp
// FUNCTION: 0x0046AFF0
Renderer::LightGroup::~LightGroup()
{
    ClearKeepStorage();
}

// From src/Rendering/0x0046B040_Renderer_LightState_LightState.cpp
// FUNCTION: 0x0046B040
Renderer::LightState::~LightState()
{
    unk204 = 0.0f;
}

namespace Renderer
{
// FUNCTION: 0x0046B0E0
LightSlot::LightSlot(const General::SafePointer<ObjectNodeLightReference> &ref, bool flag, unsigned char fadingIn)
    : light(ref)
{
    light.MakeWeak();
    fadeSeconds = 0.0f;
    fadeState = fadingIn ? 1 : 2;
    chosen = flag;
}

} // namespace Renderer

// FUNCTION: 0x0046B150
void Renderer::LightGroup::AddLight(const General::SafePointer<ObjectNodeLightReference> &choice, bool chosen,
                                    bool fade)
{
    LightSlot *slot = new LightSlot(choice, chosen, fade);
    slots.push_back(slot);
}

// From src/Rendering/0x0046B1E0_Renderer_LightState_SetDefaultProbeCube.cpp
// FUNCTION: 0x0046B1E0
void Renderer::LightState::SetDefaultProbeCube()
{
    envMapHandle = TexManager::TextureManager::Get()->Load(g_defaultBlackCubemapName, 0, 0);
    currentProbe = 0;
}

// From src/Rendering/0x0046B260_Renderer_LightState_Fill.cpp
// FUNCTION: 0x0046B260
void Renderer::LightState::Fill(void *ambient)
{
    static const int s_dynamicPositionRegisters[] = {9, 10, 0};
    static const int s_dynamicColourRegisters[] = {11, 12, 0};
    static const int s_staticPositionRegisters[] = {0, 5, 7};
    static const int s_staticColourRegisters[] = {1, 6, 8};

    filledGeneration = g_materialApplyGeneration;
    SetVector(lightParams[4], 0.0, 0.0, 0.0, 1.0);
    float *ambientColour = (float *)ambient;
    lightParams[4].x = ambientColour[0] + 0.0f;
    lightParams[4].y = ambientColour[1] + 0.0f;
    lightParams[4].z = ambientColour[2] + 0.0f;

    unsigned ambientCount = ambientGroup.size();
    if (ambientCount)
    {
        for (unsigned i = 0; i < ambientCount; ++i)
        {
            LightSlot *const &slot = ambientGroup[i];
            if (slot->light.target)
            {
                // ObjectNodeAmbientLight::Color is ICF-folded with ObjectNodePointLight::Color (0x0053CD90).
                GraphicsStructures::ObjectNodePointLight *light =
                    static_cast<GraphicsStructures::ObjectNodePointLight *>(slot->light.Get()->node);
                __declspec(align(16)) LightColour color = {0, 0, 0, 0};
                light->Color(&color.r);
                AddVector(lightParams[4], color.r, color.g);
                lightParams[4].z += color.b;
            }
        }
    }

    flag1f0 = 1;
    GraphicsStructures::ObjectNodePointLight *light;
    unsigned index;
    unsigned dynamicCount;
    dynamicCount = dynamicGroup.slots.size();
    __declspec(align(16)) struct
    {
        float x, y, z, w;
    } pos;
    pos.x = 0.0;
    pos.y = 0.0;
    pos.z = 0.0;

    Math::Vector4f *const &colourBase = lightParams;
    for (index = 0; index < dynamicCount; ++index)
    {
        LightSlot *slot = dynamicGroup[index];
        if (slot->light.target)
        {
            light = (GraphicsStructures::ObjectNodePointLight *)dynamicGroup[index]->light.Get()->node;
            Math::Vector4f *positionParam = LightRegister(lightParams, s_dynamicPositionRegisters[index]);
            Math::Vector4f *colourParam = LightRegister(colourBase, s_dynamicColourRegisters[index]);
            light->GetPosition(&pos.x);
            positionParam->x = pos.x;
            positionParam->y = pos.y;
            positionParam->z = pos.z;
            positionParam->w = light->Reach();
            float slotWeight = slot->Weight();
            float intensity = light->flickerMultiplier * light->intensity;
            float weight = intensity * slotWeight;
            __declspec(align(16)) LightColour color = {0, 0, 0, 0};
            light->Color(&color.r);
            colourParam->x = color.r * weight;
            colourParam->y = color.g * weight;
            colourParam->z = weight * color.b;
            colourParam->w = color.w;
        }
    }

    for (unsigned count = dynamicCount; count < dynamicRegisters; ++count)
    {
        Math::Vector4f *positionParam = LightRegister(lightParams, s_dynamicPositionRegisters[count]);
        Math::Vector4f *colourParam = LightRegister(lightParams, s_dynamicColourRegisters[count]);
        positionParam->x = 0.0;
        positionParam->y = 0.0;
        positionParam->z = 0.0;
        positionParam->w = 0.0;
        colourParam->x = 0.0;
        colourParam->y = 0.0;
        colourParam->z = 0.0;
        colourParam->w = 0.0;
    }

    unsigned staticCount;
    staticCount = staticGroup.slots.size();
    for (index = 0; index < staticCount; ++index)
    {
        LightSlot *slot = staticGroup[index];
        if (slot->light.target)
        {
            light = (GraphicsStructures::ObjectNodePointLight *)slot->light.Get()->node;
            Math::Vector4f *positionParam = LightRegister(lightParams, s_staticPositionRegisters[index]);
            Math::Vector4f *colourParam = LightRegister(lightParams, s_staticColourRegisters[index]);
            light->GetPosition(&pos.x);
            positionParam->x = pos.x;
            positionParam->y = pos.y;
            positionParam->z = pos.z;
            positionParam->w = light->Reach();
            float slotWeight = slot->Weight();
            float intensity = light->flickerMultiplier * light->intensity;
            float weight = intensity * slotWeight;
            __declspec(align(16)) LightColour color = {0, 0, 0, 0};
            light->Color(&color.r);
            colourParam->x = color.r * weight;
            colourParam->y = color.g * weight;
            colourParam->z = weight * color.b;
            colourParam->w = color.w;
        }
    }
    flag1f1 = 1;

    for (unsigned count = staticCount; count < staticRegisters; ++count)
    {
        Math::Vector4f *positionParam = LightRegister(lightParams, s_staticPositionRegisters[count]);
        Math::Vector4f *colourParam = LightRegister(lightParams, s_staticColourRegisters[count]);
        positionParam->x = 0.0;
        positionParam->y = 0.0;
        positionParam->z = 0.0;
        positionParam->w = 0.0;
        colourParam->x = 0.0;
        colourParam->y = 0.0;
        colourParam->z = 0.0;
        colourParam->w = 0.0;
    }

    unsigned probeCount;
    probeCount = probeGroup.slots.size();
    if (probeCount)
    {
        if (IsSet(probeGroup[0]->light))
        {
            GraphicsStructures::ObjectNodeLightProbe *probe =
                (GraphicsStructures::ObjectNodeLightProbe *)probeGroup[0]->light.Get()->node;
            if (probe == currentProbe && g_gameRenderingEnabled)
                return;
            Multithreading::SynchSafePointer< ::Graphics::Texture> *probeHandle =
                (Multithreading::SynchSafePointer< ::Graphics::Texture> *)probe->GetEnvMapHandle();
            envMapHandle = *probeHandle;
            envMapHandle.MakeWeak();
            CopyMatrixRows(irradianceRed, probe->GetIrradianceRed());
            CopyMatrixRows(irradianceGreen, probe->GetIrradianceGreen());
            CopyMatrixRows(irradianceBlue, probe->GetIrradianceBlue());
            currentProbe = probe;
            return;
        }
    }

    if (currentProbe)
    {
        envMapHandle = TexManager::TextureManager::Get()->Load(g_defaultBlackCubemapName, 1, 0);
        CopyMatrixRows(irradianceBlue, Math::Matrix4x4f::GetZero());
        CopyMatrixRows(irradianceGreen, irradianceBlue);
        CopyMatrixRows(irradianceRed, irradianceGreen);
        currentProbe = 0;
    }
}

// From src/Rendering/0x0046B920_Renderer_LightState_LightState.cpp
// FUNCTION: 0x0046B920
Renderer::LightState::LightState()
{
    sunShare = 1.0f;
    flag1f0 = 0;
    flag1f1 = 0;
    filledGeneration = -1;
    int r = rand() / 0x7fff;
    unk204 = (float)r * 0.009999999776482582;
    void *p = irradianceRed;
    blocks.push_back(p);
    p = irradianceGreen;
    blocks.push_back(p);
    p = irradianceBlue;
    blocks.push_back(p);
    SetDefaultProbeCube();
    CopyMatrixRows(irradianceRed, Math::Matrix4x4f::GetZero());
    CopyMatrixRows(irradianceGreen, Math::Matrix4x4f::GetZero());
    CopyMatrixRows(irradianceBlue, Math::Matrix4x4f::GetZero());
    Reset(0);
}

// FUNCTION: 0x0046BAE0
void Renderer::LightState::Teardown()
{
    this->~LightState();
}

// From src/Rendering/0x0046BAF0_Renderer_LightState_ProvideLightParams.cpp
// FUNCTION: 0x0046BAF0
void Renderer::LightState::ProvideLightParams(void *node, void **outData, unsigned int *outSize, void *ambient)
{
    if (g_materialApplyGeneration != filledGeneration)
    {
        Fill(ambient);
    }
    *outData = lightParams;
    *outSize = 0xd0;
}

// From src/Rendering/0x0046BB30_Renderer_LightState_ProvideLightProbeCube.cpp
// FUNCTION: 0x0046BB30
void Renderer::LightState::ProvideLightProbeCube(void **outData, unsigned int *outSize, void *ambient)
{
    if (g_materialApplyGeneration != filledGeneration)
    {
        Fill(ambient);
    }
    *outData = &envMapHandle;
    *outSize = 8;
}

// FUNCTION: 0x0046BB70
void Renderer::LightState::SetMode(int value)
{
    Reset(value);
}

// From src/Rendering/0x0046BB80_Renderer_LightState_SetSun.cpp
// FUNCTION: 0x0046BB80
void Renderer::LightState::SetSun(float *direction, float *colour)
{
    lightParams[2].x = direction[0];
    lightParams[2].y = direction[1];
    lightParams[2].z = direction[2];
    lightParams[2].w = direction[3];
    lightParams[3].x = colour[0];
    lightParams[3].y = colour[1];
    lightParams[3].z = colour[2];
    lightParams[3].w = colour[3];
}

// From
// src/Rendering/0x0046BC40_Renderer_LightState_ProvideLightProbeIrradiance.cpp
// FUNCTION: 0x0046BC40
void Renderer::LightState::ProvideLightProbeIrradiance(void *node, void **outData, unsigned int *outSize, void *ambient)
{
    static __m128 s_irradiance[12];
    if (g_materialApplyGeneration != filledGeneration)
    {
        Fill(ambient);
    }
    unsigned int count;
    void **p;
    if (blocks.RawFirst() == 0 || (count = blocks.RawLast() - blocks.RawFirst()) == 0)
    {
        p = &s_defaultIrradiancePtr;
    }
    else
    {
        if (!(count > 0))
        {
            _invalid_parameter_noinfo();
        }
        p = blocks.RawFirst();
    }
    CopyIrradianceBlock(s_irradiance, (const __m128 *)*p);

    p = &(blocks.size() > 1 ? blocks.RawFirst()[1] : s_defaultIrradiancePtr);
    CopyIrradianceBlock(s_irradiance + 4, (const __m128 *)*p);

    p = &(blocks.size() > 2 ? blocks.RawFirst()[2] : s_defaultIrradiancePtr);
    CopyIrradianceBlock(s_irradiance + 8, (const __m128 *)*p);

    *outData = s_irradiance;
    *outSize = 0xc0;
}

// From
// src/Rendering/0x0046BE70_Renderer_LightState_SetShaderControlBooleans.cpp
// FUNCTION: 0x0046BE70
void Renderer::LightState::SetShaderControlBooleans(ShaderControlBooleans *booleans, bool asFloat)
{
    bool value = !dynamicGroup.slots.empty() && dynamicGroup[0]->fadeState != 0;
    booleans->SetBoolean(0, asFloat, value);
    value = staticGroup.slots.size() > 1 && staticGroup[1]->fadeState != 0;
    booleans->SetBoolean(1, asFloat, value);
    value = staticGroup.slots.size() > 2 && staticGroup[2]->fadeState != 0;
    booleans->SetBoolean(2, asFloat, value);
    value = lightParams[3].w > 0.0f;
    booleans->SetBoolean(3, asFloat, value);
}

// From src/Rendering/0x0046C440_Renderer_LightState_LightState_Complete.cpp
// FUNCTION: 0x0046C440
Renderer::LightStateOwner::LightStateOwner() : lightsStamp(0), layoutStamp(0), frameStamp(0), useOwnerBounds(false)
{
    if (g_lightStateVec4Array13.size() != 13)
        g_lightStateVec4Array13.resize(13);
    if (g_lightStateVec4Array14.size() != 14)
        g_lightStateVec4Array14.resize(14);
}

float Renderer::LightState::s_fadeRate = 4.0f;

void *Renderer::LightState::s_defaultIrradiancePtr;
