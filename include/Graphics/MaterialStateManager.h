#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/MaterialSamplerState.h"
#include "Graphics/MaterialState.h"
#include <utility>
#include <limits.h>
#include "dao_vc8_intrin.h"
#include "Multithreading/SynchSafePointer.h"

namespace Graphics
{
class GraphicsDriver;

class MaterialStateManager : public IMemoryFootprint
{
  public:
    virtual ~MaterialStateManager();
    virtual void GetMemoryFootprint(int *main, int *other);
    virtual void PurgeExpired();
    MaterialStateManager();
    void BeginState(Multithreading::SynchSafePointer<MaterialState> *state);
    void LoadDefaults();
    void ApplyState(Multithreading::SynchSafePointer<MaterialState> *state);
    void SetState(Multithreading::SynchSafePointer<MaterialState> *state);
    void Shutdown();
    void Register(Multithreading::SynchSafePointer<MaterialState>);
    Multithreading::SynchSafePointer<MaterialState> Load(const ECBase::ECString *name,
                                                         GraphicsDriver *device);             // 0x004FC720
    Multithreading::SynchSafePointer<MaterialState> FindOrLoad(const ECBase::ECString *name); // 0x004FC960
    static ECBase::ECString s_defaultStateName;
    static MaterialStateManager *Get();
    ECBase::ECDynArray<Multithreading::SynchSafePointer<MaterialState> > registeredStates;
    Multithreading::SynchSafePointer<MaterialState> defaultState;
    Multithreading::SynchSafePointer<MaterialState> currentState;
    unsigned activeSamplerMask;
    GraphicsDriver *graphicsDriver;
    unsigned char renderStateOverrideBuffers[2][51];
    unsigned char *renderStateOverrides;
    unsigned char *previousRenderStateOverrides;
    int defaultRenderStates[51];
    int defaultSamplerStates[16][12];
    unsigned char samplerStateOverrideBuffers[2][192];
    unsigned char *samplerStateOverrides;
    unsigned char *previousSamplerStateOverrides;
    unsigned char forceSeparateAlphaBlend;
};
} // namespace Graphics
