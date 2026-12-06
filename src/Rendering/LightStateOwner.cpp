#include "Renderer/LightSlot.h"
#include "Renderer/LightState.h"
#include "Math/Float4.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/LightGroup.h"
#include <stddef.h>
#include <vector>

extern unsigned int g_materialApplyGeneration;

extern "C" void __cdecl _invalid_parameter_noinfo(void);

static __forceinline void CopyIrradianceBlock(__m128 *d, const __m128 *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

namespace std
{
template __declspec(noinline) void vector<Math::Float4>::resize(unsigned int);
}

void *Renderer::LightState::s_defaultIrradiancePtr;

ECBase::ECDynArray<Math::Float4> g_lightStateVec4Array13(0), g_lightStateVec4Array14(0);
// FUNCTION: 0x00ACE780 `dynamic initializer for 'g_lightStateVec4Array13''
// FUNCTION: 0x00ACE7A0 `dynamic initializer for 'g_lightStateVec4Array14''
// FUNCTION: 0x00AD5500 `dynamic atexit destructor for 'g_lightStateVec4Array13''
// FUNCTION: 0x00AD5510 `dynamic atexit destructor for 'g_lightStateVec4Array14''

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
