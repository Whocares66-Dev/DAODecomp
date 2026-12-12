#pragma once
#include "Graphics/MaterialTextureParam.h"
#include "Multithreading/SynchSafePointer.h"
namespace ECBase { class ECString; }

namespace Graphics
{

class MaterialTextureParamRef : public MaterialTextureParam
{
  public:
    MaterialTextureParamRef(unsigned short stage, const ECBase::ECString *name,
                            const ECBase::PoolCharString *samplerName)
        : MaterialTextureParam(stage, *name, *samplerName, 0)
    {
        valueReference = 0;
    }
    virtual void GetMemoryFootprint(int *own, int *children);
    virtual int GetType()
    {
        return 8;
    }
    virtual void *GetValueReference();
    static MaterialTextureParamRef *Create(const ECBase::ECString *name, const ECBase::PoolCharString *samplerName,
                                           unsigned short stage);
    Multithreading::SynchSafePointer<Texture> *valueReference; // +0x48
};
} // namespace Graphics
