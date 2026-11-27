#include "Graphics/TemplateShaderParam.h"

#include "Graphics/MaterialParameterBlock.h"

namespace Graphics {

// The footprint callers keep a pointer in EDX across this out-of-line call.
__declspec(noinline) void MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own += 0x24;
}

// FUNCTION: 0x0050FA80
template<>
TemplateShaderParam<float>::TemplateShaderParam(const void* name, int usage)
    : MaterialParam(usage)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(const_cast<void*>(name));
}

// FUNCTION: 0x0050FBB0
template<>
TemplateShaderParam<float>::~TemplateShaderParam()
{
}

// FUNCTION: 0x0050FBE0
template<>
TemplateShaderParam<Math::Matrix4x4f>::TemplateShaderParam(const void* name, int usage)
    : MaterialParam(usage)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(const_cast<void*>(name));
}

// FUNCTION: 0x0050FC50
template<>
void TemplateShaderParam<Math::Matrix4x4f>::GetMemoryFootprint(int* own, int* children)
{
    int baseSize;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseSize, &baseChildren);
    *own += baseSize + 0x80;
    *children += baseChildren;
}

// FUNCTION: 0x0050FCB0
template<>
void TemplateShaderParam<Math::Matrix4x4f>::SetValue(const void* data, unsigned int, void* block)
{
    MaterialParameterBlock* parameters = static_cast<MaterialParameterBlock*>(block);
    if (flag1C != 0) {
        Math::Matrix4x4f transposed;
        const_cast<Math::Matrix4x4f*>(static_cast<const Math::Matrix4x4f*>(data))
            ->Transpose(&transposed);
        parameters->WriteParameter(this, &transposed, sizeof(transposed));
        return;
    }
    parameters->WriteParameter(this, const_cast<void*>(data), sizeof(Math::Matrix4x4f));
}

// FUNCTION: 0x0050FD00
template<>
TemplateShaderParam<Math::Matrix4x4f>::~TemplateShaderParam()
{
}

// FUNCTION: 0x0050FD10
template<>
TemplateShaderParam<Math::Vector4f>::TemplateShaderParam(const void* name, int usage)
    : MaterialParam(usage), value(0.0f, 0.0f, 0.0f, 1.0f)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(const_cast<void*>(name));
}

// FUNCTION: 0x0050FDD0
template<>
TemplateShaderParam<Math::Vector4f>::~TemplateShaderParam()
{
}

// FUNCTION: 0x0050FDE0
template<>
TemplateShaderParam<Math::Color4f>::TemplateShaderParam(const void* name, int usage)
    : MaterialParam(usage)
{
    unkAfterValue0 = 0;
    unkAfterValue4 = 0;
    SetName(const_cast<void*>(name));
}

// FUNCTION: 0x0050FE60
template<>
void TemplateShaderParam<Math::Color4f>::GetMemoryFootprint(int* own, int* children)
{
    int baseSize;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseSize, &baseChildren);
    *own += baseSize + sizeof(*this);
    *children += baseChildren;
}

// FUNCTION: 0x0050FEA0
template<>
TemplateShaderParam<Math::Color4f>::~TemplateShaderParam()
{
}

// FUNCTION: 0x0050FF50
template<>
void TemplateShaderParam<float>::SetValue(const void* data, unsigned int, void* block)
{
    static_cast<MaterialParameterBlock*>(block)->WriteFloatParameter(this, const_cast<void*>(data));
}

// FUNCTION: 0x0050FF70
template<>
void TemplateShaderParam<Math::Vector4f>::SetValue(const void* data, unsigned int, void* block)
{
    static_cast<MaterialParameterBlock*>(block)->WriteVector4Parameter(this, data);
}

// FUNCTION: 0x005100B0
template<>
MaterialParam* TemplateShaderParam<float>::Create(const void* name)
{
    return new TemplateShaderParam<float>(name, 0);
}

// FUNCTION: 0x00510120
template<>
MaterialParam* TemplateShaderParam<Math::Vector4f>::Create(const void* name)
{
    return new TemplateShaderParam<Math::Vector4f>(name, 0);
}

// FUNCTION: 0x00510270
template<>
MaterialParam* TemplateShaderParam<Math::Color4f>::Create(const void* name)
{
    return new TemplateShaderParam<Math::Color4f>(name, 0);
}

// FUNCTION: 0x005102E0
template<>
MaterialParam* TemplateShaderParam<Math::Matrix4x4f>::Create(const void* name)
{
    return new TemplateShaderParam<Math::Matrix4x4f>(name, 0);
}

}
