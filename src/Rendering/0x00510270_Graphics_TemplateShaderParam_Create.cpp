#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
namespace Math { struct Color4f { float r, g, b, a; }; }

namespace Graphics {
template <class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(const void* name, int usage);
    virtual ~TemplateShaderParam();
    virtual bool Apply(void* vs, void* ps, void* unknown, void* driver);
    virtual void vf18();
    virtual void SetValue(const void* data, unsigned int size, void* block);
    int unk24;
    T value;
    int unk40;
    static void* Create(const void* name);
};
}

// FUNCTION: 0x00510270
void* Graphics::TemplateShaderParam<Math::Color4f>::Create(const void* name)
{
    Graphics::TemplateShaderParam<Math::Color4f>* p = new Graphics::TemplateShaderParam<Math::Color4f>(name, 0);
    return p;
}

