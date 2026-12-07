#pragma once
#include "Graphics/MaterialPass.h"
namespace Graphics
{
struct TechniquePassState
{
    int data[3];
    TechniquePassState();
    // out of line: the exe calls an empty body here, folded with every other
    // empty member (0x005BDCF0)
    ~TechniquePassState();
};
class MaterialTechnique : public IMemoryFootprint
{
  public:
    virtual ~MaterialTechnique();
    virtual void GetMemoryFootprint(int *, int *);
    virtual std::wstring *GetName();                         // 0x006EF100
    virtual ECBase::ECDynArray<MaterialPass *> *GetPasses(); // 0x0050FC90
    virtual MaterialPass *GetPass(unsigned int);
    bool ValidatePasses();
    bool Validate();
    bool IsValid(); // folded getter of +0x20
    void VisitShaders(void *);
    MaterialTechnique();
    void AddPass(MaterialPass *);
    std::wstring name;
    bool isValid;
    unsigned char passesLoaded, canBatch, unk23;
    TechniquePassState pr;
    ECBase::ECDynArray<MaterialPass *> passes;
};
} // namespace Graphics
