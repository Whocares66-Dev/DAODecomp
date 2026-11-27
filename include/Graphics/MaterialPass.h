#pragma once
#include "Graphics/VertexStreamMask.h"
#include "Graphics/IMemoryFootprint.h"
#include "ResourceHandle.h"
#include <windows.h>
#include <xutility>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include <string>
#include <vector>

namespace Graphics {
class MaterialParameterBlock;
class ParameterRequest;
class MaterialArtParameter;
class MaterialParam;
class MaterialState;

class MaterialPass : public IMemoryFootprint {
public:
    virtual void GetMemoryFootprint(int*, int*);
    virtual bool Load();
    // slot 3 (vftable 0x00AF434C: 0x00506550, ret 0x14, al result; MaterialObjectInstance::Render 0x004F5840 calls it per pass)
    virtual bool Apply(void* batch, void* context, void* drawArg, MaterialParameterBlock* block, unsigned int force);
    virtual bool Validate();
    virtual void Rebind();
    virtual void ApplyParameter();
    virtual bool vf1C();

    ResourceHandle* GetStateBlockRef();  // 0x00503950
    void* FindStateBlockEntry(int state);
    void SetStateOverride(void*);  // 0x005060B0
    VertexStreamMask* GetVertexStreamMask();
    void VisitShaders(void*);

    // what the material builder calls (MaterialPassTemp::BuildPass 0x0050AF10, MaterialTechniqueTemp::Build 0x0050BC10)
    MaterialPass();                                                     // the builder allocates 0x114 bytes for it
    void* SetVertexShaderName(const std::wstring& name);                // 0x00503980
    void* SetPixelShaderName(const std::wstring& name);
    void LoadStateBlock(const std::wstring& name);
    void SetRequiredStreams(void* streams);
    void AddParameter(MaterialArtParameter* parameter);
    void AddBinding(MaterialParam* parameter);
    void SetName(const void* name);                                     // the folded empty 0x00455850
    void InitParameterBlock(MaterialParameterBlock* block);             // 0x005063B0 (ret 4)
    ECBase::ECDynArray<MaterialArtParameter*>* GetArtParameters();      // 0x00439320 (Stub::GetAddress_0x68)

    static unsigned int __cdecl AllocParameterBytes(unsigned int bytes);  // 0x00505C10
    static void __cdecl ResetParameterPool();                             // 0x00505C90

    static void* s_parameterPoolBlock;
    static unsigned int s_parameterPoolUsed;
    static ECBase::ECDynArray<void*> s_parameterPoolFullBlocks;

    ECBase::ECString vertexShaderName;                          // +0x04
    ECBase::ECString pixelShaderName;                           // +0x20
    unsigned char data3C[0x18];                                 // +0x3C
    Multithreading::SynchSafePointer<MaterialState> state;      // +0x54
    Multithreading::SynchSafePointer<MaterialState> stateOverride;  // +0x5C
    bool valid;                                                 // +0x64
    unsigned char pad65[3];                                     // +0x65
    ECBase::ECDynArray<MaterialArtParameter*> artParameters;    // +0x68
    unsigned char data78[0x20];                                 // +0x78
    // +0x98: the parameter requests MaterialObjectInstance::ApplyPassParameters 0x004F3340 walks (ECDynArray::GetRange
    // 0x005D2480 on pass+0x98, each element handed to ProvideParameter)
    ECBase::ECDynArray<ParameterRequest*> parameterRequests;
    unsigned char dataA8[0x48];
    // +0xF0: the constant register count MaterialObjectInstance::PreparePassBlock 0x004F4358 hands to
    // MaterialParameterBlock::Allocate
    unsigned int registers;
    unsigned char dataF4[0x20];
};
}
