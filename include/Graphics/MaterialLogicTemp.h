#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

namespace Graphics
{
class MaterialLogicBlock;
class MaterialTechniqueTemp;

// The material builder's <Logic> (kind 4). vftable 0x00AF4D84: Build
// 0x0050AE10, ReadAttributes 0x00508F10, GetKind, GetName and GetBlock (folded
// getters of +8 and +0x38), SetName (folded 0x0050C500), SetTechnique
// 0x005095E0, AddPass (folded with MaterialTechniqueTemp's 0x0050C3D0: the
// child goes into the array at +0x24), AddTestFlags 0x00509590. 0x40 bytes:
// constructor 0x0050C070, destructor 0x0050BB20.
class MaterialLogicTemp : public MaterialBuilderTemp
{
  public:
    MaterialLogicTemp();
    virtual ~MaterialLogicTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t **attributes);
    virtual const ECBase::ECString *GetName(); // slot 4 (folded 0x004F9390)
    virtual MaterialLogicBlock *GetBlock();    // slot 5 (folded 0x00870300)
    virtual void SetName(const ECBase::ECString &name);
    virtual void SetTechnique(MaterialTechniqueTemp *child);
    virtual void AddPass(MaterialLogicTemp *child);
    virtual void AddTestFlags(unsigned int flags);

    ECBase::ECString name;                        // +0x08
    ECBase::ECDynArray<MaterialLogicTemp *> data; // +0x24, the child blocks
    unsigned int testFlags;                       // +0x34
    MaterialLogicBlock *block;                    // +0x38, built by Build
    MaterialTechniqueTemp *technique;             // +0x3C
};
} // namespace Graphics
