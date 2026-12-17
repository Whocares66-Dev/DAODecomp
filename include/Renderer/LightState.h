#pragma once
#include "dao_vc8_intrin.h"
#include "Multithreading/SynchSafePointer.h"
#include "Math/Vector4f.h"
#include "Math/Matrix4x4f.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include "Renderer/LightGroup.h"

namespace Graphics
{
class IRenderableNode;
class Texture;
class MaterialObjectInstance;
} // namespace Graphics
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
    ECBase::ECDynArray<Math::Matrix4x4f *> blocks;
    int pad12c;
    Math::Matrix4x4f irradianceRed, irradianceGreen, irradianceBlue;
    // +0x1F0, +0x1F1: Fill 0x0046B260 sets the first before it writes the dynamic light
    // registers and the second after it has written the static ones
    char dynamicLightsFilled, staticLightsFilled;
    char pad1f2[2];
    unsigned staticRegisters, dynamicRegisters;
    int filledGeneration;
    float sunShare, jitter;
    int mode;
    int pad20c;
    static float s_fadeRate;
    LightState();
    ~LightState();
    void Reset(int value);
    void SetMode(int value); // 0x0046BB70: Reset(value)
    void EaseSun(float target, char snap);
    void SetDefaultProbeCube();
    void Fill(float *ambient);
    void ProvideLightParams(Graphics::IRenderableNode *node, void **outData, unsigned *outSize, float *ambient);
    void ProvideLightProbeCube(void **outData, unsigned *outSize, float *ambient);
    void SetSun(float *direction, float *colour);
    void ProvideLightProbeIrradiance(Graphics::IRenderableNode *node, void **outData, unsigned *outSize,
                                     float *ambient);
    void SetShaderControlBooleans(Graphics::MaterialObjectInstance *, bool);
};
// The complete owner adds scheduling state after the reusable light state.
class LightStateOwner : public LightState
{
  public:
    LightStateOwner();  // 0x0046C440
    ~LightStateOwner(); // 0x0046BAE0
    int lightsStamp, layoutStamp, frameStamp;
    bool useOwnerBounds;
};
} // namespace Renderer
