// Candidate for 0x0050FEA0 Graphics::TemplateShaderParam<Math::Color4f>::~TemplateShaderParam<Math::Color4f>

#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace Math {
struct Color4f { float r, g, b, a; };
}

namespace Graphics {
template <class T>
class TemplateShaderParam : public IMemoryFootprint {
public:
    virtual ~TemplateShaderParam();
    virtual void GetMemoryFootprint(int*, int*);
};

template <>
class TemplateShaderParam<Math::Color4f> : public IMemoryFootprint {
public:
    virtual ~TemplateShaderParam();
    virtual void GetMemoryFootprint(int*, int*);
};
}

// FUNCTION: 0x0050FEA0
Graphics::TemplateShaderParam<Math::Color4f>::~TemplateShaderParam()
{
}
