#include "Graphics/TemplateShaderParam.h"

template<class T> bool Graphics::TemplateShaderParam<T>::Apply(void* vs, void* ps, void* unknown, void* driver)
{
    return true;
}

// FUNCTION: 0x00510020 Graphics::TemplateShaderParam<float>::Apply
template bool Graphics::TemplateShaderParam<float>::Apply(void* vs, void* ps, void* unknown, void* driver);
