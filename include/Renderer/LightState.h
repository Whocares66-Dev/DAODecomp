#pragma once
#include "dao_vc8_intrin.h"
#include "Multithreading/SynchSafePointer.h"
namespace Graphics
{
class Texture;
}
#include "Math/Matrix4x4f.h"
#include "Renderer/ShaderControlBooleans.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include "Renderer/LightGroup.h"
// The exe calls these members as functions of their own (~LightState 0x0046B040
// calls _Tidy 0x0046C760).
namespace std
{
template <> void vector<void *>::_Tidy() throw();
template <> void vector<Renderer::LightSlot *>::_Tidy();
} // namespace std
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
    LightState();
    ~LightState();
    void Reset(int value);
    void SetMode(int value); // 0x0046BB70: Reset(value)
    void Teardown();         // 0x0046BAE0: the destructor out of line
    void EaseSun(float target, char snap);
    void SetDefaultProbeCube();
    void Fill(void *ambient);
    void ProvideLightParams(void *node, void **outData, unsigned *outSize, void *ambient);
    void ProvideLightProbeCube(void **outData, unsigned *outSize, void *ambient);
    void SetSun(float *direction, float *colour);
    void ProvideLightProbeIrradiance(void *node, void **outData, unsigned *outSize, void *ambient);
    void SetShaderControlBooleans(ShaderControlBooleans *, bool);
    void *LightState_Complete();
};
// The complete owner adds scheduling state after the reusable light state.
class LightStateOwner : public LightState
{
  public:
    int lightsStamp, layoutStamp, frameStamp;
    bool useOwnerBounds;
};
} // namespace Renderer
