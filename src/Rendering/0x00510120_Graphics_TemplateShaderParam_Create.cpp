#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
namespace Math {
struct Vector4f { float x, y, z, w; };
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
    static void* Create(const void* name);
    int unk24;
    int unk28;
    int unk2C;
    T value;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
};
}

// FUNCTION: 0x00510120
template <>
void* Graphics::TemplateShaderParam<Math::Vector4f>::Create(const void* name)
{
    return new Graphics::TemplateShaderParam<Math::Vector4f>(name, 0);
}
