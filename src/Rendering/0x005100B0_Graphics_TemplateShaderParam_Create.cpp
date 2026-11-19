namespace Graphics {
class MaterialParam {
public:
    MaterialParam(int kind);
    virtual ~MaterialParam();
    void SetName(void* name);
    int pad[9];
};

template <class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(void* name, int kind);
    virtual ~TemplateShaderParam();
    static void* Create(const void* name);
    int unk28;
    int unk2C;
};
}

// FUNCTION: 0x005100B0
template <>
void* Graphics::TemplateShaderParam<float>::Create(const void* name)
{
    return new Graphics::TemplateShaderParam<float>((void*)name, 0);
}
