#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
namespace Math {
class Matrix4x4f;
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
    char pad24[0x4c];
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
