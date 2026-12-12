// The original translation unit of the object 0x0046A430..0x0046C4F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Renderer/LightSlot.h"
#include "Renderer/LightState.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Math/Float4.h"
#include <stdlib.h>
#include <math.h>
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "GraphicsStructures/ObjectNodeAmbientLight.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "TexManager/TextureManager.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/LightGroup.h"
#include "Renderer/LightList.h"
#include <vector>
#include "General/SafePointerBodies.h"

// LightManagerDefault emits the copy constructor and Reset. Instantiate MakeWeak below.
extern template class General::SafePointer<Renderer::ObjectNodeLightReference>;

extern Eclipse::IGraphicsInternal *g_graphics;

extern ECBase::ECString g_defaultBlackCubemapName;

unsigned int g_materialApplyGeneration;

unsigned char g_gameRenderingEnabled;

static const int s_staticPositionRegisters[] = {0, 5, 7};
static const int s_staticColourRegisters[] = {1, 6, 8};
static const int s_dynamicPositionRegisters[] = {9, 10, 0};
static const int s_dynamicColourRegisters[] = {11, 12, 0};
static const float s_fadeOutSeconds = 0.25f;
static const float s_jitterScale = 0.01f;

static inline Math::Vector4f *LightRegister(Math::Vector4f *const &base, int index)
{
    return base + index;
}

namespace Renderer
{
struct LightSlotLess
{
    bool operator()(LightSlot *left, LightSlot *right) const
    {
        return LightList::LightBefore(left->light.Get()->node, right->light.Get()->node);
    }
};

// FUNCTION: 0x0046A430
void LightSlot::SetFadeState(int state)
{
    if ((fadeState == 3 && state == 1) || (fadeState == 1 && state == 3))
    {
        fadeState = state;
        fadeSeconds = s_fadeOutSeconds - fadeSeconds;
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
        return r;
    }
    case 2:
        return 1.0f;
    case 3: {
        double v = fadeSeconds * LightState::s_fadeRate;
        if (!(v < 1.0))
        {
            v = 1.0;
        }
        return 1.0 - v;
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
    dynamicRegisters = 2;
    staticRegisters = 3;
    switch (value)
    {
    case 1:
        memset(lightParams, 0, sizeof(lightParams));
        break;
    default:
        memset(lightParams, 0, sizeof(lightParams));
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
        float m = (fabs(diff) < step) ? fabs(diff) : step;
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

// FUNCTION: 0x0046A5C0
template <> int General::SafePointerList<Renderer::ObjectNodeLightReference>::ReleaseStrongReference()
{
    int count = --strongCount;
    if (count == 0)
    {
        delete this;
        return 0;
    }
    return count;
}

// FUNCTION: 0x0046A5E0 General::SafePointer<Renderer::ObjectNodeLightReference>::MakeWeak
template void General::SafePointer<Renderer::ObjectNodeLightReference>::MakeWeak();

namespace Renderer
{
// FUNCTION: 0x0046A600 std::_Med3<Renderer::LightSlot **,Renderer::LightSlotLess>
// FUNCTION: 0x0046A6A0 std::_Push_heap<Renderer::LightSlot **,int,Renderer::LightSlot *,Renderer::LightSlotLess>
// FUNCTION: 0x0046A720 std::_Median<Renderer::LightSlot **,Renderer::LightSlotLess>
// FUNCTION: 0x0046A7D0 std::_Adjust_heap<Renderer::LightSlot **,int,Renderer::LightSlot *,Renderer::LightSlotLess>
// FUNCTION: 0x0046A860 std::_Unguarded_partition<Renderer::LightSlot **,Renderer::LightSlotLess>
// FUNCTION: 0x0046AAA0 std::_Insertion_sort<Renderer::LightSlot **,Renderer::LightSlotLess>
// FUNCTION: 0x0046ABA0 std::_Make_heap<Renderer::LightSlot **,int,Renderer::LightSlot *,Renderer::LightSlotLess>
// FUNCTION: 0x0046ABE0 std::_Sort_heap<Renderer::LightSlot **,Renderer::LightSlotLess>

// FUNCTION: 0x0046AC30
LightSlot::~LightSlot()
{
    fadeSeconds = 0.0f;
    fadeState = 0;
    chosen = false;
    // light releases its reference through its destructor.
}

} // namespace Renderer

// FUNCTION: 0x0046AC50 std::_Sort<Renderer::LightSlot **,int,Renderer::LightSlotLess>

// FUNCTION: 0x0046AD40
void Renderer::LightGroup::RemoveSlot(unsigned int index)
{
    delete slots[index];
    slots.RemoveAt(index);
}

// From src/Rendering/0x0046AD90_Renderer_LightGroup_AdvanceFades.cpp
// FUNCTION: 0x0046AD90
int Renderer::LightGroup::AdvanceFades(unsigned char force)
{
    if (size() == 0)
        return 0;
    int removed = 0;
    for (int i = static_cast<int>(size()) - 1; i >= 0; --i)
    {
        LightSlot *slot = slots[i];
        if (slot->light.target == 0)
        {
            RemoveSlot(i);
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
                        RemoveSlot(i);
                        ++removed;
                    }
                }
            }
        }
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
    unsigned int count = slots.size();
    for (unsigned int i = 0; i < count; ++i)
        delete slots.ElementAt(i);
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
void Renderer::LightState::Fill(float *ambient)
{
    filledGeneration = g_materialApplyGeneration;
    Math::Vector4f &ambientParam = lightParams[4];
    ambientParam.x = 0.0f;
    ambientParam.y = 0.0f;
    ambientParam.z = 0.0f;
    ambientParam.w = 1.0f;
    ambientParam.x += ambient[0];
    ambientParam.y += ambient[1];
    ambientParam.z += ambient[2];

    unsigned ambientCount = ambientGroup.size();
    if (ambientCount)
    {
        for (unsigned i = 0; i < ambientCount; ++i)
        {
            LightSlot *const &slot = ambientGroup[i];
            if (slot->light.target)
            {
                GraphicsStructures::ObjectNodeAmbientLight *light =
                    static_cast<GraphicsStructures::ObjectNodeAmbientLight *>(slot->light.Get()->node);
                Math::Vector4f color(0, 0, 0, 0);
                light->Color(&color.x);
                ambientParam.x += color.x;
                ambientParam.y += color.y;
                ambientParam.z += color.z;
            }
        }
    }

    flag1f0 = 1;
    GraphicsStructures::ObjectNodePointLight *light;
    unsigned index;
    unsigned dynamicCount = dynamicGroup.size();
    Math::Vector4f pos(0.0f, 0.0f, 0.0f);

    Math::Vector4f *const &colourBase = lightParams;
    for (index = 0; index < dynamicCount; ++index)
    {
        LightSlot *slot = dynamicGroup[index];
        if (slot->light.target)
        {
            light = static_cast<GraphicsStructures::ObjectNodePointLight *>(dynamicGroup[index]->light.Get()->node);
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
            Math::Vector4f color(0, 0, 0, 0);
            light->Color(&color.x);
            colourParam->x = color.x * weight;
            colourParam->y = color.y * weight;
            colourParam->z = weight * color.z;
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

    unsigned staticCount = staticGroup.size();
    for (index = 0; index < staticCount; ++index)
    {
        LightSlot *slot = staticGroup[index];
        if (slot->light.target)
        {
            light = static_cast<GraphicsStructures::ObjectNodePointLight *>(slot->light.Get()->node);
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
            Math::Vector4f color(0, 0, 0, 0);
            light->Color(&color.x);
            colourParam->x = color.x * weight;
            colourParam->y = color.y * weight;
            colourParam->z = weight * color.z;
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

    unsigned probeCount = probeGroup.size();
    if (probeCount)
    {
        const General::SafePointer<ObjectNodeLightReference> &probeLight = probeGroup[0]->light;
        if (probeLight.target != 0)
        {
            GraphicsStructures::ObjectNodeLightProbe *probe =
                static_cast<GraphicsStructures::ObjectNodeLightProbe *>(probeGroup[0]->light.Get()->node);
            if (probe == currentProbe && g_gameRenderingEnabled)
                return;
            Multithreading::SynchSafePointer< ::Graphics::Texture> *probeHandle = probe->GetEnvMapHandle();
            envMapHandle = *probeHandle;
            envMapHandle.MakeWeak();
            irradianceRed = *probe->GetIrradianceRed();
            irradianceGreen = *probe->GetIrradianceGreen();
            irradianceBlue = *probe->GetIrradianceBlue();
            currentProbe = probe;
            return;
        }
    }

    if (currentProbe)
    {
        envMapHandle = TexManager::TextureManager::Get()->Load(g_defaultBlackCubemapName, 1, 0);
        irradianceBlue = *Math::Matrix4x4f::GetZero();
        irradianceGreen = irradianceBlue;
        irradianceRed = irradianceGreen;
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
    unk204 = r * s_jitterScale;
    blocks.push_back(&irradianceRed);
    blocks.push_back(&irradianceGreen);
    blocks.push_back(&irradianceBlue);
    SetDefaultProbeCube();
    irradianceRed = *Math::Matrix4x4f::GetZero();
    irradianceGreen = *Math::Matrix4x4f::GetZero();
    irradianceBlue = *Math::Matrix4x4f::GetZero();
    Reset(0);
}

float Renderer::LightState::s_fadeRate = 4.0f;

static inline void CopyIrradianceBlock(__m128 *d, const Math::Matrix4x4f &matrix)
{
    d[0] = matrix.row[0];
    d[1] = matrix.row[1];
    d[2] = matrix.row[2];
    d[3] = matrix.row[3];
}

ECBase::ECDynArray<Math::Float4> g_lightStateVec4Array13(0), g_lightStateVec4Array14(0);
// FUNCTION: 0x00ACE780 `dynamic initializer for 'g_lightStateVec4Array13''
// FUNCTION: 0x00ACE7A0 `dynamic initializer for 'g_lightStateVec4Array14''
// FUNCTION: 0x00AD5500 `dynamic atexit destructor for 'g_lightStateVec4Array13''
// FUNCTION: 0x00AD5510 `dynamic atexit destructor for 'g_lightStateVec4Array14''

// FUNCTION: 0x0046BAE0
Renderer::LightStateOwner::~LightStateOwner()
{
}

// From src/Rendering/0x0046BAF0_Renderer_LightState_ProvideLightParams.cpp
// FUNCTION: 0x0046BAF0
void Renderer::LightState::ProvideLightParams(Graphics::IRenderableNode *node, void **outData, unsigned int *outSize,
                                              float *ambient)
{
    if (g_materialApplyGeneration != filledGeneration)
    {
        Fill(ambient);
    }
    *outData = lightParams;
    *outSize = sizeof(lightParams);
}

// From src/Rendering/0x0046BB30_Renderer_LightState_ProvideLightProbeCube.cpp
// FUNCTION: 0x0046BB30
void Renderer::LightState::ProvideLightProbeCube(void **outData, unsigned int *outSize, float *ambient)
{
    if (g_materialApplyGeneration != filledGeneration)
    {
        Fill(ambient);
    }
    *outData = &envMapHandle;
    *outSize = sizeof(envMapHandle);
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

// FUNCTION: 0x0046BBC0 std::_Uninit_copy<Math::Float4 *,Math::Float4 *,std::allocator<Math::Float4> >

// From
// src/Rendering/0x0046BC40_Renderer_LightState_ProvideLightProbeIrradiance.cpp
// FUNCTION: 0x0046BC40
void Renderer::LightState::ProvideLightProbeIrradiance(Graphics::IRenderableNode *node, void **outData,
                                                       unsigned int *outSize, float *ambient)
{
    static __m128 s_irradiance[12];
    if (g_materialApplyGeneration != filledGeneration)
    {
        Fill(ambient);
    }
    CopyIrradianceBlock(s_irradiance, *blocks[0]);
    CopyIrradianceBlock(s_irradiance + 4, *blocks[1]);
    CopyIrradianceBlock(s_irradiance + 8, *blocks[2]);

    *outData = s_irradiance;
    *outSize = sizeof(s_irradiance);
}

// FUNCTION: 0x0046BD80 stdext::unchecked_copy<Math::Float4 *,Math::Float4 *>
// FUNCTION: 0x0046BDC0 std::fill<Math::Float4 *,Math::Float4>
// FUNCTION: 0x0046BDF0 std::_Uninit_fill_n<Math::Float4 *,unsigned int,Math::Float4,std::allocator<Math::Float4> >

// From
// src/Rendering/0x0046BE70_Renderer_LightState_SetShaderControlBooleans.cpp
// FUNCTION: 0x0046BE70
void Renderer::LightState::SetShaderControlBooleans(Graphics::MaterialObjectInstance *booleans, bool asFloat)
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

// FUNCTION: 0x0046BF90 stdext::_Unchecked_move_backward<Math::Float4 *,Math::Float4 *>
// FUNCTION: 0x0046BFD0 std::vector<Math::Float4>::_Ufill
// FUNCTION: 0x0046C010 std::vector<Math::Float4>::erase
// FUNCTION: 0x0046C060 std::vector<Math::Float4>::_Umove<Math::Float4 *>
// FUNCTION: 0x0046C090 std::vector<Math::Float4>::_Insert_n
// FUNCTION: 0x0046C2F0 std::vector<Math::Float4>::resize(unsigned int,Math::Float4)
// FUNCTION: 0x0046C3B0 ECBase::ECDynArray<Math::Float4>::ECDynArray
// FUNCTION: 0x0046C420 std::vector<Math::Float4>::resize(unsigned int)
template __declspec(noinline) void std::vector<Math::Float4>::resize(unsigned int);

// From src/Rendering/0x0046C440_Renderer_LightState_LightState_Complete.cpp
// FUNCTION: 0x0046C440
Renderer::LightStateOwner::LightStateOwner() : lightsStamp(0), layoutStamp(0), frameStamp(0), useOwnerBounds(false)
{
    if (g_lightStateVec4Array13.size() != 13)
        g_lightStateVec4Array13.resize(13);
    if (g_lightStateVec4Array14.size() != 14)
        g_lightStateVec4Array14.resize(14);
}
