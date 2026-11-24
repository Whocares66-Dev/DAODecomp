#pragma once
#include "Graphics/VertexStreamMask.h"
#include "Graphics/IMemoryFootprint.h"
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
 virtual bool Load(); virtual void Apply(); virtual bool Validate(); virtual void Rebind(); virtual void ApplyParameter(); virtual bool vf1C();
 VertexStreamMask* GetVertexStreamMask(); void VisitShaders(void*);
};
class MaterialTechnique : public IMemoryFootprint {
public:
 virtual ~MaterialTechnique(); virtual void GetMemoryFootprint(int*, int*); virtual void vf08(); virtual std::vector<MaterialPass*>* vf0C(); virtual void* GetPass(unsigned int);
 bool ValidatePasses(); bool Validate(); void VisitShaders(void*); MaterialTechnique(); void AddPass(MaterialPass*);
 std::wstring name; bool unk20; unsigned char unk21, unk22, unk23;
 TechniquePassState pr; ECBase::ECDynArray<MaterialPass*> passes;
};
}
