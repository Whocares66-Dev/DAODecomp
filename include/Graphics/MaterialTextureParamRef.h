#pragma once
#include "Graphics/MaterialTextureParam.h"

namespace Graphics
{

class MaterialTextureParamRef : public MaterialTextureParam
{
  public:
    MaterialTextureParamRef(unsigned short stage, void *name, void *samplerName)
        : MaterialTextureParam(stage, *static_cast<const ECBase::ECString *>(name),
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
    static void *Create(void *name, void *samplerName, unsigned short stage);
    void *valueReference; // +0x48: the value SetValue is given (a render target's texture handle)
};
} // namespace Graphics
