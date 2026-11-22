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
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
    virtual void vf18();
    virtual void SetValue(const void* data, unsigned int size, void* block);
    int pad24[3];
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
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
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
