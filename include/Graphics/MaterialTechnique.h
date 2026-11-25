#pragma once
#include "Graphics/VertexStreamMask.h"
#include "Graphics/IMemoryFootprint.h"
#include "ResourceHandle.h"
#include <windows.h>
#include <xutility>
#include "ECBase/ECDynArray.h"
#include <string>
#include <vector>
namespace Graphics {

struct TechniquePassState {
    int data[3];
    TechniquePassState();
    // out of line: the exe calls an empty body here, folded with every other empty member (0x005BDCF0)
    ~TechniquePassState();
};
class MaterialPass : public IMemoryFootprint { public:
 virtual void GetMemoryFootprint(int*, int*); virtual bool Load(); virtual void Apply(); virtual bool Validate(); virtual void Rebind(); virtual void ApplyParameter(); virtual bool vf1C();
 ResourceHandle* GetStateBlockRef();  // 0x00503950
 void* FindStateBlockEntry(int state);
 void SetStateOverride(void*);  // 0x005060B0
 VertexStreamMask* GetVertexStreamMask(); void VisitShaders(void*);
 // what the material builder calls (MaterialPassTemp::BuildPass 0x0050AF10, MaterialTechniqueTemp::Build 0x0050BC10)
 MaterialPass();                                                     // the builder allocates 0x114 bytes for it
 void* SetVertexShaderName(const std::wstring& name);                // 0x00503980
 void* SetPixelShaderName(const std::wstring& name);
 void LoadStateBlock(const std::wstring& name);
 void SetRequiredStreams(void* streams);
 void AddParameter(class MaterialArtParameter* parameter);
 void AddBinding(class MaterialParam* parameter);
 void SetName(const void* name);                                     // the folded empty 0x00455850
 unsigned char data[0x110];  // +0x04: 0x114 bytes (the builder's new); fields not declared yet
};
class MaterialTechnique : public IMemoryFootprint {
public:
 virtual ~MaterialTechnique(); virtual void GetMemoryFootprint(int*, int*); virtual void vf08(); virtual std::vector<MaterialPass*>* vf0C(); virtual void* GetPass(unsigned int);
 bool ValidatePasses(); bool Validate(); void VisitShaders(void*); MaterialTechnique(); void AddPass(MaterialPass*);
 std::wstring name; bool unk20; unsigned char unk21, unk22, unk23;
 TechniquePassState pr; ECBase::ECDynArray<MaterialPass*> passes;
};
}
