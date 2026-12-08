#pragma once
// Graphics::TemplateShaderParamRef<T>: a TemplateShaderParam that reads its
// value through a pointer. The float instance is 0x34 bytes with its pointer at
// +0x30. The Vector4f instance is 0x60 with its pointer at +0x50. Instances:
// float (vftable 0x00AF5238, Create 0x005104B0), Math::Vector4f (0x00AF526C,
// Create 0x00510530). Twelve slots: the base's eleven, slot 7 overridden, slot
// 11 new.
#include "Graphics/TemplateShaderParam.h"
#include "Math/Vector4f.h"

namespace Graphics
{
template <class T> class TemplateShaderParamRef : public TemplateShaderParam<T>
{
  public:
    TemplateShaderParamRef(const ECBase::ECString *name) : TemplateShaderParam<T>(name, 0)
    {
        ref = 0;
    }
    static TemplateShaderParamRef<T> *Create(const ECBase::ECString *name); // 0x005104B0 (float)

    virtual ~TemplateShaderParamRef()
    {
    } // Inlined into the deleting destructors at 0x00510450 and 0x00510480.
    virtual void GetMemoryFootprint(int *bytes, int *other); // 0x005103C0 (float)
    virtual void *GetValueReference();                       // slot 7
    virtual void vf2C(T *value);                             // slot 11: stores the reference

    T *ref;
};
} // namespace Graphics
typedef char TemplateShaderParamRef_float_size[sizeof(Graphics::TemplateShaderParamRef<float>) == 0x34 ? 1 : -1];
typedef char
    TemplateShaderParamRef_vector_size[sizeof(Graphics::TemplateShaderParamRef<Math::Vector4f>) == 0x60 ? 1 : -1];
