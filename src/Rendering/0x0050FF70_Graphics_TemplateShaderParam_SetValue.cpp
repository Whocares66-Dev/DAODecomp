#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/TemplateShaderParam.h"
#include "Math/Vector4f.h"

namespace Graphics {


template <class T>
TemplateShaderParam<T>::~TemplateShaderParam() {}
}

// FUNCTION: 0x0050FF70
void Graphics::TemplateShaderParam<Math::Vector4f>::SetValue(const void* data, unsigned int size, void* block)
{
    ((Graphics::MaterialParameterBlock*)block)->WriteVector4Parameter(this, data);
}
