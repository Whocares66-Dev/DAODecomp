#pragma once
#include "Graphics/MaterialTextureParam.h"
namespace ECBase { class ECString; }

namespace Graphics
{

class MaterialTextureParamRef : public MaterialTextureParam
{
  public:
    MaterialTextureParamRef(unsigned short stage, ECBase::ECString *name, void *samplerName)
        : MaterialTextureParam(stage, *name,
                               *static_cast<const ECBase::PoolCharString *>(samplerName), 0)
    {
        valueReference = 0;
    }
    virtual void GetMemoryFootprint(int *own, int *children);
    virtual int GetType()
    {
        return 8;
    }
    virtual void *GetValueReference();
    static void *Create(ECBase::ECString *name, void *samplerName, unsigned short stage);
    void *valueReference; // +0x48: the value SetValue is given (a render target's texture handle)
};
} // namespace Graphics
