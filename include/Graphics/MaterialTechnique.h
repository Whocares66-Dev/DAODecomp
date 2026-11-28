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
    virtual void vf08();
    virtual ECBase::ECDynArray<MaterialPass *> *vf0C();
    virtual void *GetPass(unsigned int);
    bool ValidatePasses();
    bool Validate();
    void VisitShaders(void *);
    MaterialTechnique();
    void AddPass(MaterialPass *);
    std::wstring name;
    bool unk20;
    unsigned char unk21, unk22, unk23;
    TechniquePassState pr;
    ECBase::ECDynArray<MaterialPass *> passes;
};
} // namespace Graphics
