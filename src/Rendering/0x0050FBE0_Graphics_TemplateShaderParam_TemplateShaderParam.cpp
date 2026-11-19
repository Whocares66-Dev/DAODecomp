namespace Math {
class Matrix4x4f;
}

namespace Graphics {
class MaterialParam {
public:
    MaterialParam(int kind);
    virtual ~MaterialParam();
    void SetName(void* name);
    char pad4[0x6c];
};

template <class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(const void* name, int usage);
    virtual ~TemplateShaderParam();
    int unk70;
    int unk74;
};
}

// FUNCTION: 0x0050FBE0
template <>
Graphics::TemplateShaderParam<Math::Matrix4x4f>::TemplateShaderParam(const void* name, int usage)
    : MaterialParam(usage)
{
    unk70 = 0;
    unk74 = 0;
    SetName((void*)name);
}
