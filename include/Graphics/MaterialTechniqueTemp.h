#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

namespace Graphics
{
class MaterialPassTemp;
class MaterialTechnique;

// The material builder's <Technique> (kind 8). vftable 0x00AF4D60: Build
// 0x0050BC10, ReadAttributes 0x00508FD0, GetKind, GetName and GetTechnique
// (folded getters of +8 and +0x34), SetName (folded 0x0050C500), AddPass
// 0x0050C3D0. 0x38 bytes: constructor 0x0050C100, destructor 0x0050B8C0.
class MaterialTechniqueTemp : public MaterialBuilderTemp
{
  public:
    MaterialTechniqueTemp();
    virtual ~MaterialTechniqueTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t **attributes);
    virtual const ECBase::ECString *GetName(); // slot 4 (folded 0x004F9390)
    virtual MaterialTechnique *GetTechnique(); // slot 5 (folded 0x00A53690)
    virtual void SetName(const ECBase::ECString &name);
    virtual void AddPass(MaterialPassTemp *child);

    ECBase::ECString name;                         // +0x08
    ECBase::ECDynArray<MaterialPassTemp *> passes; // +0x24
    MaterialTechnique *technique;                  // +0x34, built by Build
};
} // namespace Graphics
