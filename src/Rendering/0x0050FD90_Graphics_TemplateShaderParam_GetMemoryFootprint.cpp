#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
namespace Math {
class Vector4f {
public:
    float m[16];
};
}

namespace Graphics {
template <class T>
class TemplateShaderParam {
public:
    void GetMemoryFootprint(int* own, int* children);
};
}

__declspec(noinline) void Graphics::MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}

// FUNCTION: 0x0050FD90
template <>
void Graphics::TemplateShaderParam<Math::Vector4f>::GetMemoryFootprint(int* own, int* children)
{
    int* pOwn = own;
    int* pChildren = children;
    *own = 0;
    *children = 0;
    ((Graphics::MaterialParam*)this)->Graphics::MaterialParam::GetMemoryFootprint((int*)&own, (int*)&children);
    *pOwn += (unsigned int)own + 0x50;
    *pChildren += (unsigned int)children;
}
