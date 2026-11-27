#include "Graphics/MaterialParameterBlock.h"
#include "Graphics/TemplateShaderParam.h"
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)



// FUNCTION: 0x0050FCB0
template <>
void Graphics::TemplateShaderParam<Math::Matrix4x4f>::SetValue(const void* data, unsigned int size, void* block)
{
    if (flag1C != 0) {
        __declspec(align(16)) float tmp[16];
        ((Math::Matrix4x4f*)data)->Transpose((Math::Matrix4x4f*)tmp);
        ((MaterialParameterBlock*)block)->WriteParameter(this, tmp, 0x40);
        return;
    }
    ((MaterialParameterBlock*)block)->WriteParameter(this, (void*)data, 0x40);
}
