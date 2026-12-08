#pragma once
#include "Graphics/MaterialBuilderTemp.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"

namespace Graphics
{
class Material;
class MaterialSemanticTemp;

// The material builder's <Material> (kind 1). vftable 0x00AF4DB0: Build
// 0x0050B2E0, ReadAttributes 0x00508D60, GetKind (folded 0x00A222A0), SetName
// 0x0050C280, AddSemantic 0x0050C170, GetMaterial 0x0050D070. 0x3C bytes:
// constructor 0x0050CFC0, destructor 0x0050C190.
class MaterialTemp : public MaterialBuilderTemp
{
  public:
    MaterialTemp(Multithreading::SynchSafePointer<Material> material);
    virtual ~MaterialTemp();
    virtual void Build();
    virtual void ReadAttributes(const wchar_t **attributes);
    virtual void SetName(const ECBase::ECString &name);
    virtual void AddSemantic(MaterialSemanticTemp *child);
    virtual Multithreading::SynchSafePointer<Material> GetMaterial();

    ECBase::ECDynArray<MaterialSemanticTemp *> semantics; // +0x08
    ECBase::ECString name;                                // +0x18
    Multithreading::SynchSafePointer<Material> handle;    // +0x34
};
} // namespace Graphics
