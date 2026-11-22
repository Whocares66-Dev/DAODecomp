#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
namespace Math {
struct Vector4f {
    Vector4f() : x(0), y(0), z(0), w(1) {}
    float x, y, z, w;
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
    int pad24[3];
    T value;
    int unk40;
    int unk44;
};
}

// FUNCTION: 0x0050FD10
template <>
Graphics::TemplateShaderParam<Math::Vector4f>::TemplateShaderParam(const void* name, int usage) : MaterialParam(usage)
{
    unk40 = 0;
    unk44 = 0;
    SetName((void*)name);
}
