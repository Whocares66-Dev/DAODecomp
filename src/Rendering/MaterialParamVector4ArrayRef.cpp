// The original translation unit of the object 0x00510090..0x00510350 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Graphics/MaterialParamVector4ArrayRef.h"
#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/MaterialParam.h"
#include "Graphics/MaterialTextureParam.h"
#include "Graphics/MaterialTextureParamRef.h"
#include "Graphics/TemplateShaderParam.h"
#include "Graphics/TemplateShaderParamRef.h"
#include "Graphics/MaterialParameterNames.h"
#include "Graphics/Texture.h"
#include "Math/Matrix4x4f.h"
#include "Math/Vector4f.h"
#include "Multithreading/SynchSafePointer.h"

namespace Graphics
{

template <class T> unsigned int TemplateShaderParam<T>::GetValueSize()
{
    return sizeof(T);
}

template <class T> bool TemplateShaderParam<T>::Apply(void *vs, void *ps, void *unknown, void *driver)
{
    return true;
}

} // namespace Graphics

namespace Graphics
{
// FUNCTION: 0x005100B0
template <> MaterialParam *TemplateShaderParam<float>::Create(const void *name)
{
    return new TemplateShaderParam<float>(name, 0);
}

// FUNCTION: 0x00510120
template <> MaterialParam *TemplateShaderParam<Math::Vector4f>::Create(const void *name)
{
    return new TemplateShaderParam<Math::Vector4f>(name, 0);
}

} // namespace Graphics

namespace Graphics
{
// FUNCTION: 0x00510270
template <> MaterialParam *TemplateShaderParam<Math::Color4f>::Create(const void *name)
{
    return new TemplateShaderParam<Math::Color4f>(name, 0);
}

// FUNCTION: 0x005102E0
template <> MaterialParam *TemplateShaderParam<Math::Matrix4x4f>::Create(const void *name)
{
    return new TemplateShaderParam<Math::Matrix4x4f>(name, 0);
}

// the exe folds this trivial body with bytes b001c21000cc (0x00510020)
bool Graphics::MaterialParamVector4ArrayRef::Apply(void *, void *, void *, void *)
{
    return 1;
}
} // namespace Graphics
