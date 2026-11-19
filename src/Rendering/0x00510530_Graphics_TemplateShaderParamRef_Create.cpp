namespace Math {
struct Vector4f {
    Vector4f() : x(0), y(0), z(0), w(1) {}
    float x, y, z, w;
};
}

namespace Graphics {
class MaterialParam {
public:
    MaterialParam(int kind);
    virtual ~MaterialParam();
    void SetName(void* name);
    int pad[11];
};

template <class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(const void* name, int usage);
    virtual ~TemplateShaderParam();
    T value;
    int unk40;
    int unk44;
};

template <class T>
class TemplateShaderParamRef : public TemplateShaderParam<T> {
public:
    TemplateShaderParamRef(const void* name) : TemplateShaderParam<T>(name, 0) {
        unk50 = 0;
    }
    virtual ~TemplateShaderParamRef() {}
    static void* Create(const void* name);
    int pad48[2];
    int unk50;
    int pad54[3];
};
}

// FUNCTION: 0x00510530
template <>
void* Graphics::TemplateShaderParamRef<Math::Vector4f>::Create(const void* name)
{
    return new TemplateShaderParamRef<Math::Vector4f>(name);
}
