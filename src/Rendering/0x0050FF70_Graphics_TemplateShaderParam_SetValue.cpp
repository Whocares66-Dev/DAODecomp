namespace Math {
struct Vector4f { float x, y, z, w; };
}

namespace Graphics {
class MaterialParameterBlock {
public:
    void WriteVector4Parameter(void* param, const void* data);
};

template <class T>
class TemplateShaderParam {
public:
    virtual ~TemplateShaderParam();
    void SetValue(const void* data, unsigned int size, void* block);
};

template <class T>
TemplateShaderParam<T>::~TemplateShaderParam() {}
}

// FUNCTION: 0x0050FF70
void Graphics::TemplateShaderParam<Math::Vector4f>::SetValue(const void* data, unsigned int size, void* block)
{
    ((Graphics::MaterialParameterBlock*)block)->WriteVector4Parameter(this, data);
}
