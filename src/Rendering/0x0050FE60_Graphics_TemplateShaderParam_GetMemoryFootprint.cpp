#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
namespace Math {
struct Color4f { float c[4]; };
}

namespace Graphics {


__declspec(noinline) void MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}

template <class T>
class TemplateShaderParam;

template <>
class TemplateShaderParam<Math::Color4f> : public MaterialParam {
public:
    void GetMemoryFootprint(int* bytes, int* other);
};
}

// FUNCTION: 0x0050FE60
void Graphics::TemplateShaderParam<Math::Color4f>::GetMemoryFootprint(int* bytes, int* other)
{
    int* pb = bytes;
    int* po = other;
    *pb = 0;
    *po = 0;
    MaterialParam::GetMemoryFootprint((int*)&bytes, (int*)&other);
    *pb = *pb + (unsigned int)bytes + 0x3c;
    *po = *po + (unsigned int)other;
}
