namespace Math {
struct Vector4f { float x, y, z, w; };
}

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
    static void* Create(const void* name);
    int unk28;
    int unk2C;
    T value;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
};
}

// FUNCTION: 0x00510120
template <>
void* Graphics::TemplateShaderParam<Math::Vector4f>::Create(const void* name)
{
    return new Graphics::TemplateShaderParam<Math::Vector4f>(name, 0);
}
