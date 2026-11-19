// Candidate for 0x0050FEA0 Graphics::TemplateShaderParam<Math::Color4f>::~TemplateShaderParam<Math::Color4f>

namespace Math {
struct Color4f { float r, g, b, a; };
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

template <>
class TemplateShaderParam<Math::Color4f> : public IMemoryFootprint {
public:
    virtual ~TemplateShaderParam();
};
}

// FUNCTION: 0x0050FEA0
Graphics::TemplateShaderParam<Math::Color4f>::~TemplateShaderParam()
{
}
