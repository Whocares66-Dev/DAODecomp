#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)

namespace Graphics {
class MaterialParameterBlock {
public:
    void WriteParameter(void* param, void* src, unsigned int bytes);
};

template <class T>
class TemplateShaderParam {
public:
    int pad0[7];
    unsigned char flag1C;
    void SetValue(const void* data, unsigned int size, void* block);
};
}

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
