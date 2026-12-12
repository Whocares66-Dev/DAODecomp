#pragma once
#include "Graphics/MaterialParam.h"
namespace ECBase { class ECString; }

namespace Graphics
{
class MaterialParameterBlock;
class MaterialParamRef : public Graphics::MaterialParam
{
  public:
    virtual bool Apply(VertexShader *vs, PixelShader *ps, MaterialParameterBlock *block,
                       GraphicsDriver *driver); // override slot 5, matched, 0x0050F910
    virtual int GetType()
    {
        return 7;
    } /* override slot 6, not yet matched */
    virtual void SetValue(const void *data, unsigned size,
                          MaterialParameterBlock *block); // override slot 8, matched, 0x00510000
    MaterialParamRef(const ECBase::ECString *name);
    static MaterialParamRef *Create(const ECBase::ECString *name);
    unsigned size;    // +0x24
    const void *data; // +0x28
};
} // namespace Graphics
