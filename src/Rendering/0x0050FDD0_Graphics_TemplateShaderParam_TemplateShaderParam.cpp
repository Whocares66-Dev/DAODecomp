// Candidate for 0x0050FDD0 Graphics::TemplateShaderParam<Math::Vector4f>::~TemplateShaderParam<Math::Vector4f>.

#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace Math {
struct Vector4f;
}

namespace Graphics {
template <class T>
class TemplateShaderParam;

template <>
class TemplateShaderParam<Math::Vector4f> : public IMemoryFootprint {
public:
    virtual ~TemplateShaderParam();
    virtual void GetMemoryFootprint(int*, int*);
};
}

// FUNCTION: 0x0050FDD0
Graphics::TemplateShaderParam<Math::Vector4f>::~TemplateShaderParam() {}
