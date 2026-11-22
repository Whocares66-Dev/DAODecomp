#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
namespace Math {

}

namespace Graphics {
class MaterialParam {
public:
    MaterialParam(int kind);
    virtual ~MaterialParam();
    void SetName(void* name);
    int pad[9];
};

template <class T>
class TemplateShaderParam : public MaterialParam {
public:
    TemplateShaderParam(const void* name, int usage);
    virtual ~TemplateShaderParam();
    static void* Create(const void* name);
    int unk28;
    int unk2C;
    T value;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
};
}

// FUNCTION: 0x005102E0
template <>
void* Graphics::TemplateShaderParam<Math::Matrix4x4f>::Create(const void* name)
{
    return new Graphics::TemplateShaderParam<Math::Matrix4x4f>(name, 0);
}
