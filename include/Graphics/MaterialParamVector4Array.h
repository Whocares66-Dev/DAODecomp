#pragma once
#include "Graphics/MaterialParam.h"
#include "Graphics/IMemoryFootprint.h"
namespace ECBase { class ECString; }

namespace Graphics
{
class MaterialParameterBlock;
class MaterialParamVector4Array : public Graphics::MaterialParam
{
  public:
    virtual bool Apply(VertexShader *a, PixelShader *b, MaterialParameterBlock *block, GraphicsDriver *device); /* override slot 5, not yet matched */
    virtual int GetType();                                       /* override slot 6, not yet matched */
    virtual void SetValue(const void *data, unsigned int size,
                          MaterialParameterBlock *block); // override slot 8, matched, 0x00510090
    MaterialParamVector4Array(const ECBase::ECString *name);
    static MaterialParamVector4Array *Create(const ECBase::ECString *name);
};
} // namespace Graphics
