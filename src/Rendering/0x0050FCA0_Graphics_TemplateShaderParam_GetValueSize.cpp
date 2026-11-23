#include "Math/Matrix4x4f.h"
#include "Graphics/TemplateShaderParam.h"

template<class T> unsigned int Graphics::TemplateShaderParam<T>::GetValueSize()
{
    return sizeof(T);
}

// FUNCTION: 0x0050FCA0 Graphics::TemplateShaderParam<Math::Matrix4x4f>::GetValueSize
template unsigned int Graphics::TemplateShaderParam<Math::Matrix4x4f>::GetValueSize();
