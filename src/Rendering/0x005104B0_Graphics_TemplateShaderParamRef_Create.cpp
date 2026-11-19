namespace Graphics {
class MaterialParam {
public:
    MaterialParam(int kind);
    virtual ~MaterialParam();
    void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};

template<class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(void* name, int kind);
    int pad0[11];
};

template<class T>
class TemplateShaderParamRef : public TemplateShaderParam<T> {
public:
    TemplateShaderParamRef(void* name);
    static void* Create(const void* name);
    virtual ~TemplateShaderParamRef();
    void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
    unsigned int unk30;
};

template<>
class TemplateShaderParamRef<float> : public TemplateShaderParam<float> {
public:
    TemplateShaderParamRef(void* name) : TemplateShaderParam<float>(name, 0) { unk30 = 0; }
    static void* Create(const void* name);
    virtual ~TemplateShaderParamRef();
    void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
    unsigned int unk30;
};
}

// FUNCTION: 0x005104B0
void* Graphics::TemplateShaderParamRef<float>::Create(const void* name)
{
    return new TemplateShaderParamRef<float>((void*)name);
}
