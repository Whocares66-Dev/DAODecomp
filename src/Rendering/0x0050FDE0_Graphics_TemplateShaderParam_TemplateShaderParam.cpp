#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
namespace Math {
struct Color4f {
    Color4f() : r(0), g(0), b(0), a(0) {}
    float r, g, b, a;
};
}

namespace Graphics {
template <class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(const void* name, int usage);
    virtual ~TemplateShaderParam();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
    virtual void vf18();
    virtual void SetValue(const void* data, unsigned int size, void* block);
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
