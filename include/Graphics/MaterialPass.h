#pragma once
#include "Graphics/VertexStreamMask.h"
#include "Graphics/IMemoryFootprint.h"
#include <windows.h>
#include <xutility>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include <string>
#include <vector>
namespace Graphics
{
struct DeviceStatePair;
}
namespace Renderer
{
class RenderContext;
}
namespace Graphics
{
class Batch;
}

namespace Graphics
{
class MemoryFootprintTally;
class MaterialParameterBlock;
class MaterialArtParameter;
class MaterialParam;
class MaterialState;
class MaterialVertexShader;
class MaterialPixelShader;
class VertexShader;
class PixelShader;

struct ParamRange
{
    unsigned int slotOffset;
    unsigned int startRegister;
    unsigned int count;
    bool floatFlag;
};

class MaterialPass : public IMemoryFootprint
{
  public:
    virtual ~MaterialPass();                                 // 0x00504C40
    virtual void GetMemoryFootprint(int *size, int *shared); // 0x00504230
    virtual bool Load();                                     // 0x00506520
    // slot 3 (vftable 0x00AF434C: 0x00506550, ret 0x14, al result;
    // MaterialObjectInstance::Render 0x004F5840 calls it per pass)
    virtual bool Apply(Graphics::Batch *batch, Renderer::RenderContext *context, int instanceCount,
                       MaterialParameterBlock *block,
                       unsigned int force);                                             // 0x00506550
    virtual bool Validate();                                                            // 0x005040F0
    virtual void Rebind();                                                              // 0x00505ED0
    virtual void ApplyParameter(MaterialParam *binding, MaterialParameterBlock *block); // 0x00503D40
    virtual bool vf1C();

    bool IsValid(); // folded with MaterialEffectPass::Validate at 0x00503970
    Multithreading::SynchSafePointer<MaterialState> *GetStateBlockRef();                       // 0x00503950
    DeviceStatePair *FindStateBlockEntry(int state);                                           // 0x00503B50
    void SetStateOverride(const Multithreading::SynchSafePointer<MaterialState> &stateHandle); // 0x005060B0
    VertexStreamMask *GetVertexStreamMask();                                                   // 0x00503960
    bool HasVertexStream(int usage);                                                           // 0x005039A0
    void VisitShaders(MemoryFootprintTally *tally);                                            // 0x00503B70
    VertexShader *GetVertexShaderHandle();                                                     // 0x00503BB0
    PixelShader *GetPixelShaderHandle();                                                       // 0x00503BC0
    void ResolveParameters();                                                                  // 0x00505150
    void AssignParameterRegisters(ECBase::ECDynArray<MaterialParam *> *parameters, unsigned int *offset,
                                  bool vertex); // 0x005043B0
    void BuildConstantRanges(ECBase::ECDynArray<MaterialParam *> *parameters,
                             bool vertex);                                                 // 0x00504F10
    void ApplyParameters(Renderer::RenderContext *context, MaterialParameterBlock *block); // 0x005049B0
    bool ApplyState();                                                                     // 0x005060C0
    bool LoadVertexShader();                                                               // 0x00506110
    bool LoadPixelShader();                                                                // 0x00506200

    // Called by MaterialPassTemp::BuildPass at 0x0050AF10.
    MaterialPass();                                                         // the builder allocates 0x114 bytes for it
    void SetVertexShaderName(const ECBase::ECString &name);                 // 0x00503980
    void SetPixelShaderName(const ECBase::ECString &name);                  // 0x00503990
    void LoadStateBlock(const ECBase::ECString &name);                      // 0x005062F0
    void SetRequiredStreams(ECBase::ECDynArray<ECBase::ECString> *streams); // 0x00503D80
    void AddParameter(MaterialArtParameter *parameter);                     // 0x00504D80
    void AddBinding(MaterialParam *parameter);                              // 0x00504DA0
    void SetName(const ECBase::ECString &name);                             // the folded empty 0x00455850
    void InitParameterBlock(MaterialParameterBlock *block);                 // 0x005063B0 (ret 4)
    ECBase::ECDynArray<MaterialArtParameter *> *GetArtParameters();         // 0x00439320 (folded get address 0x68)

    static void __cdecl ResetFrameStat();                                // 0x005039B0
    static unsigned int __cdecl AllocParameterBytes(unsigned int bytes); // 0x00505C10
    static void __cdecl ResetParameterPool();                            // 0x00505C90

    static int s_frameStat;
    static char *s_parameterPoolBlock;
    static unsigned int s_parameterPoolUsed;
    static ECBase::ECDynArray<char *> s_parameterPoolFullBlocks;

    ECBase::ECString vertexShaderName;                                   // +0x04
    ECBase::ECString pixelShaderName;                                    // +0x20
    Multithreading::SynchSafePointer<MaterialVertexShader> vertexShader; // +0x3C
    Multithreading::SynchSafePointer<MaterialPixelShader> pixelShader;   // +0x44
    VertexShader *deviceVertexShader;                                    // +0x4C
    PixelShader *devicePixelShader;                                      // +0x50
    Multithreading::SynchSafePointer<MaterialState> state;               // +0x54
    Multithreading::SynchSafePointer<MaterialState> stateOverride;       // +0x5C
    bool valid;                                                          // +0x64
    unsigned char pad65[3];                                              // +0x65
    ECBase::ECDynArray<MaterialArtParameter *> artParameters;            // +0x68
    // +0x78 / +0x88: AddBinding 0x00504DA0 files a parameter by its usage (MaterialInternalParamTemp::SetUsage
    // 0x00509870): usages from 0x20 up (Projection, View, ViewInv, ApplicationTime, FogParameters, CameraPosition)
    // here, the per-object ones below 0x20 (Object, Part, ModelView, BonePalette, LightsArray) at +0x88
    ECBase::ECDynArray<MaterialParam *> sceneParameters;  // +0x78
    ECBase::ECDynArray<MaterialParam *> objectParameters; // +0x88
    // +0x98: the parameter requests MaterialObjectInstance::ApplyPassParameters
    // 0x004F3340 walks (ECDynArray::GetRange 0x005D2480 on pass+0x98, each
    // element handed to ProvideParameter)
    ECBase::ECDynArray<MaterialParam *> parameterRequests;
    ECBase::ECDynArray<MaterialParam *> artTextureParameters; // +0xA8
    ECBase::ECDynArray<MaterialParam *> textureParameters;    // +0xB8
    ECBase::ECDynArray<MaterialParam *> constantParameters;   // +0xC8: ResolveParameters 0x00505150 puts the
                                                              // non-texture bindings here
    unsigned char dataD8[8];                                  // +0xD8
    VertexStreamMask vertexStreamMask;                        // +0xE0
    unsigned int stateFlags;                                  // +0xEC
    // +0xF0: the constant register count MaterialObjectInstance::PreparePassBlock
    // 0x004F4358 hands to MaterialParameterBlock::Allocate
    unsigned int registers;
    ECBase::ECDynArray<ParamRange> vertexRanges; // +0xF4
    ECBase::ECDynArray<ParamRange> pixelRanges;  // +0x104
};
} // namespace Graphics
