#pragma once
#include "dao_vc8_intrin.h"
#include "Multithreading/SynchSafePointer.h"
namespace Graphics
{
class Texture;
class MaterialObjectInstance;
}
#include "Math/Vector4f.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include "Renderer/LightGroup.h"
namespace GraphicsStructures
{
class ObjectNodeLightProbe;
}
namespace Renderer
{
class LightState
{
  public:
    LightGroup dynamicGroup, staticGroup, probeGroup, ambientGroup;
    Math::Vector4f lightParams[13];
    GraphicsStructures::ObjectNodeLightProbe *currentProbe;
    Multithreading::SynchSafePointer<Graphics::Texture> envMapHandle;
    ECBase::ECDynArray<void *> blocks;
    int pad12c;
    float irradianceRed[16], irradianceGreen[16], irradianceBlue[16];
    char flag1f0, flag1f1;
    char pad1f2[2];
    unsigned staticRegisters, dynamicRegisters;
    int filledGeneration;
    float sunShare, unk204;
    int unk208;
    int pad20c;
    static float s_fadeRate;
    static void *s_defaultIrradiancePtr;
    static __m128 s_irradiance[12];
    LightState();
    ~LightState();
    void Reset(int value);
    void SetMode(int value); // 0x0046BB70: Reset(value)
    void Teardown();         // 0x0046BAE0: the destructor out of line
    void EaseSun(float target, char snap);
    void SetDefaultProbeCube();
    void Fill(float *ambient);
    void ProvideLightParams(void *node, void **outData, unsigned *outSize, float *ambient);
    void ProvideLightProbeCube(void **outData, unsigned *outSize, float *ambient);
    void SetSun(float *direction, float *colour);
    void ProvideLightProbeIrradiance(void *node, void **outData, unsigned *outSize, float *ambient);
    void SetShaderControlBooleans(Graphics::MaterialObjectInstance *, bool);
};
// The complete owner adds scheduling state after the reusable light state.
class LightStateOwner : public LightState
{
  public:
    LightStateOwner(); // 0x0046C440
    int lightsStamp, layoutStamp, frameStamp;
    bool useOwnerBounds;
};
} // namespace Renderer
