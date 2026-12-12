#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include "ECBase/ECString.h"

namespace Graphics
{
class MaterialSemantic;
class MaterialLogicTemp;

// The material builder's <Semantic> (kind 2). vftable 0x00AF4598: Build
// 0x00509630, ReadAttributes 0x00508E20, GetKind, three folded getters (name
// +8, 0x00A11390, 0x00424040), SetName (folded 0x0050C500), SetRenderClass
// 0x00509760, SetLogic 0x00509620. 0x48 bytes: constructor 0x0050AC90,
// destructor 0x005096E0.
class MaterialSemanticTemp : public MaterialBuilderTemp
{
  public:
    MaterialSemanticTemp();
    virtual ~MaterialSemanticTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t **attributes);
    virtual const ECBase::ECString *GetName(); // slot 4 (folded 0x004F9390)
    virtual ECBase::ECString *vf14();          // slot 5 (folded 0x00A11390)
    virtual MaterialSemantic *GetSemantic();   // slot 6 (folded 0x00424040)
    virtual void SetName(const ECBase::ECString &name);
    virtual void SetRenderClass(const wchar_t *value);
    virtual void SetLogic(MaterialLogicTemp *child);

    ECBase::ECString name;        // +0x08
    ECBase::ECString renderClass; // +0x24
    MaterialLogicTemp *logic;     // +0x40
    MaterialSemantic *semantic;   // +0x44
};
} // namespace Graphics
