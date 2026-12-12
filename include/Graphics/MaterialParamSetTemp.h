#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

namespace Graphics
{
class MaterialParam;
class MaterialParamTemp;
class MaterialInternalParamTemp;
class MaterialArtParameter;

// The material builder's <ParameterSet> (kind 0x1000): parameters a pass can
// take by reference (ParameterSetRef). vftable 0x00AF4DD0: Build (the folded
// empty 0x005BDCF0), ReadAttributes 0x0050A140, GetKind. 0x44 bytes:
// constructor 0x0050C290, destructor 0x0050C310.
class MaterialParamSetTemp : public MaterialBuilderTemp
{
  public:
    MaterialParamSetTemp();
    virtual ~MaterialParamSetTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t **attributes);
    void CreateInternalParams(ECBase::ECDynArray<MaterialParam *> *out); // 0x0050BEF0
    void CreateParams(ECBase::ECDynArray<MaterialArtParameter *> *out);  // 0x0050BFB0
    void AddParam(MaterialParamTemp *child);                             // folded with MaterialTechniqueTemp::AddPass
    void AddInternalParam(MaterialInternalParamTemp *child);             // 0x0050C3E0

    ECBase::ECString name;                                          // +0x08
    ECBase::ECDynArray<MaterialParamTemp *> artParams;              // +0x24
    ECBase::ECDynArray<MaterialInternalParamTemp *> internalParams; // +0x34
};
} // namespace Graphics
