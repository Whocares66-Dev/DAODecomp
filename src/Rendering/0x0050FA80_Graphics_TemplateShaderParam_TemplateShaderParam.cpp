#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
namespace Graphics {
template <class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(void* name, int kind);
    virtual ~TemplateShaderParam();
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    virtual void vf18();
    virtual void SetValue(const void* data, unsigned int size, void* block);
    int unk24;
    int unk28;
    int unk2C;
};
}

// FUNCTION: 0x0050FA80
template <>
Graphics::TemplateShaderParam<float>::TemplateShaderParam(void* name, int kind) : MaterialParam(kind)
{
    unk28 = 0;
    unk2C = 0;
    SetName(name);
}
