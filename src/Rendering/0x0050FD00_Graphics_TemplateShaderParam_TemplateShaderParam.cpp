namespace Math {
struct Matrix4x4f { float m[16]; };
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
};

template <class T>
class TemplateShaderParam : public IMemoryFootprint {
public:
    virtual ~TemplateShaderParam();
};

template <class T>
TemplateShaderParam<T>::~TemplateShaderParam() {}
}

// FUNCTION: 0x0050FD00
Graphics::TemplateShaderParam<Math::Matrix4x4f>::~TemplateShaderParam() {}
