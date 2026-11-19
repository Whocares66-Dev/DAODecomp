namespace Graphics {
class MaterialParameterBlock {
public:
    void WriteFloatParameter(void* param, void* src);
};

template <class T>
class TemplateShaderParam {
public:
    virtual ~TemplateShaderParam();
    void SetValue(const void* data, unsigned size, void* block);
};

template <class T>
TemplateShaderParam<T>::~TemplateShaderParam() {}
}

// FUNCTION: 0x0050FF50
void Graphics::TemplateShaderParam<float>::SetValue(const void* data, unsigned size, void* block)
{
    ((MaterialParameterBlock*)block)->WriteFloatParameter(this, (void*)data);
}
