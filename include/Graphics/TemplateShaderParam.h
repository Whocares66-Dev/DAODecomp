#pragma once
#include "Graphics/MaterialParam.h"
#include "Math/Color4f.h"
#include "Math/Matrix4x4f.h"
namespace ECBase { class ECString; }

namespace Graphics
{
class MaterialParameterBlock;
// A material parameter holding one value of type T (float, Math::Vector4f,
// Math::Color4f, Math::Matrix4x4f). Vftables 0x00AF50E8 (float), 0x00AF5118
// (Matrix4x4f), 0x00AF5148 (Vector4f), 0x00AF5178 (Color4f): eleven slots,
// those below overridden.
template <class T> class TemplateShaderParam : public MaterialParam
{
  public:
    TemplateShaderParam(const ECBase::ECString *name,
                        int usage);                   // 0x0050FA80 (float), 0x0050FBE0 (Matrix4x4f), 0x0050FD10
                                                      // (Vector4f), 0x0050FDE0 (Color4f)
    static MaterialParam *Create(const ECBase::ECString *source); // 0x005100B0 (float) ...

    virtual ~TemplateShaderParam();                           // slot 0
    virtual void GetMemoryFootprint(int *own, int *children); // slot 1
    virtual bool Apply(VertexShader *vs, PixelShader *ps, MaterialParameterBlock *block,
                       GraphicsDriver *driver); // slot 5, 0x00510020 (one body for all T)
    virtual int GetType();            // slot 6: a type number (1 float, 2 Vector4f, 4 Color4f,
                                      // 5 Matrix4x4f)
    virtual void SetValue(const void *data, unsigned int size,
                          MaterialParameterBlock *block);  // slot 8
    virtual void *GetValueAddress();     // slot 9: the value's address
    virtual unsigned int GetValueSize(); // slot 10: sizeof(T)

  private:
    T value;
    int unkAfterValue0;
    int unkAfterValue4;
};

template <class T> void *TemplateShaderParam<T>::GetValueAddress()
{
    return &value;
}

template <> void *TemplateShaderParam<float>::GetValueAddress();
template <> void *TemplateShaderParam<Math::Color4f>::GetValueAddress();

template <> inline int TemplateShaderParam<float>::GetType()
{
    return 1;
}
} // namespace Graphics
