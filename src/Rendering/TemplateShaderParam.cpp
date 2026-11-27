#include "Graphics/TemplateShaderParam.h"

#include "Graphics/MaterialParameterBlock.h"
#include "Math/Matrix4x4f.h"
#include "Math/Vector4f.h"

namespace Math { class Color4f; }

namespace Graphics {

// The footprint callers keep a pointer in EDX across this out-of-line call.
__declspec(noinline) void MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own += 0x24;
}

// FUNCTION: 0x0050FBB0
template<>
TemplateShaderParam<float>::~TemplateShaderParam()
{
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

// FUNCTION: 0x0050FDD0
template<>
TemplateShaderParam<Math::Vector4f>::~TemplateShaderParam()
{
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

}
