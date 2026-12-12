#pragma once
#include "Graphics/MaterialPass.h"
#include "Graphics/VertexStreamMask.h"
namespace Graphics
{
class MaterialTechnique : public IMemoryFootprint
{
  public:
    virtual ~MaterialTechnique();
    virtual void GetMemoryFootprint(int *, int *);
    virtual ECBase::ECString *GetName();                     // 0x006EF100
    virtual ECBase::ECDynArray<MaterialPass *> *GetPasses(); // 0x0050FC90
    virtual MaterialPass *GetPass(unsigned int);
    bool ValidatePasses();
    bool Validate();
    bool IsValid(); // folded getter of +0x20
    void VisitShaders(MemoryFootprintTally *tally);
    void SetName(const ECBase::ECString &name); // 0x00503980
    MaterialTechnique();
    void AddPass(MaterialPass *);
    ECBase::ECString name;
    bool isValid;
    unsigned char passesLoaded, canBatch, unk23;
    VertexStreamMask pr;
    ECBase::ECDynArray<MaterialPass *> passes;
};
} // namespace Graphics
