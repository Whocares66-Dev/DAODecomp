namespace Math {
struct Color4f {
    Color4f() : r(0), g(0), b(0), a(0) {}
    float r, g, b, a;
};
}

namespace Graphics {
class MaterialParam {
public:
    MaterialParam(int kind);
    virtual ~MaterialParam();
    void SetName(void* name);
    int pad[8];
};

template <class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(const void* name, int usage);
    virtual ~TemplateShaderParam();
    T value;
    int unk34;
    int unk38;
};
}

// FUNCTION: 0x0050FDE0
template <>
Graphics::TemplateShaderParam<Math::Color4f>::TemplateShaderParam(const void* name, int usage) : MaterialParam(usage)
{
    unk34 = 0;
    unk38 = 0;
    SetName((void*)name);
}
