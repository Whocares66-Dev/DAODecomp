#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
namespace Graphics {
template <class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(void* name, int kind);
    virtual ~TemplateShaderParam();
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
    virtual void vf18();
    virtual void SetValue(const void* data, unsigned int size, void* block);
    static void* Create(const void* name);
    int unk24;
    int unk28;
    int unk2C;
};
}

// FUNCTION: 0x005100B0
template <>
void* Graphics::TemplateShaderParam<float>::Create(const void* name)
{
    return new Graphics::TemplateShaderParam<float>((void*)name, 0);
}
