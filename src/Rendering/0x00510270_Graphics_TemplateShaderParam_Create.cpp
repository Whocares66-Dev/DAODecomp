namespace Math { struct Color4f { float r, g, b, a; }; }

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
    TemplateShaderParam(const void* name, int usage);
    virtual ~TemplateShaderParam();
    T value;
    int unk40;
    static void* Create(const void* name);
};
}

// FUNCTION: 0x00510270
void* Graphics::TemplateShaderParam<Math::Color4f>::Create(const void* name)
{
    Graphics::TemplateShaderParam<Math::Color4f>* p = new Graphics::TemplateShaderParam<Math::Color4f>(name, 0);
    return p;
}
