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
        unk48 = 0;
    }
    virtual void GetMemoryFootprint(int *own, int *children);
    virtual int GetType() { return 8; }
    virtual void *GetValueReference();
    static void *Create(void *name, void *samplerName, unsigned short stage);
    unsigned int unk48;
};
} // namespace Graphics
