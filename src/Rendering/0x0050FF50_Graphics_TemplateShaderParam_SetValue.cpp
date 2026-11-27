#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/TemplateShaderParam.h"
namespace Graphics {


template <class T>
TemplateShaderParam<T>::~TemplateShaderParam() {}
}

// FUNCTION: 0x0050FF50
void Graphics::TemplateShaderParam<float>::SetValue(const void* data, unsigned size, void* block)
{
    ((MaterialParameterBlock*)block)->WriteFloatParameter(this, (void*)data);
}
