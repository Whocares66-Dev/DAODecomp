#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/MaterialSamplerState.h"
#include "Graphics/MaterialState.h"
#include <utility>
#include <limits.h>
#include "dao_vc8_intrin.h"
namespace Graphics
{
class GraphicsDriver;
}
#include "Multithreading/SynchSafePointer.h"
namespace Graphics
{
class MaterialShader;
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
    Multithreading::SynchSafePointer<MaterialState> Load(ECBase::ECString *, GraphicsDriver *);
    Multithreading::SynchSafePointer<MaterialState> FindOrLoad(ECBase::ECString *);
    static ECBase::ECString s_defaultStateName;
    static MaterialStateManager *Get();
    ECBase::ECDynArray<Multithreading::SynchSafePointer<MaterialState> > IMemoryFootprint_data;
    Multithreading::SynchSafePointer<MaterialState> sp14;
    Multithreading::SynchSafePointer<MaterialState> sp1c;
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
