namespace Math {
__declspec(align(16)) struct Matrix4x4f {
    float m[16];
    void Transpose(float* out);
};
}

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
        Math::Matrix4x4f tmp;
        ((Math::Matrix4x4f*)data)->Transpose(tmp.m);
        ((MaterialParameterBlock*)block)->WriteParameter(this, tmp.m, 0x40);
        return;
    }
    ((MaterialParameterBlock*)block)->WriteParameter(this, (void*)data, 0x40);
}
