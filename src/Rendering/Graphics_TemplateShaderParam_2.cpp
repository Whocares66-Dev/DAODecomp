#include "Graphics/TemplateShaderParam.h"
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)

__declspec(noinline) void Graphics::MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}

// From src/Rendering/0x0050FC50_Graphics_TemplateShaderParam_GetMemoryFootprint.cpp
// FUNCTION: 0x0050FC50
template <>
void Graphics::TemplateShaderParam<Math::Matrix4x4f>::GetMemoryFootprint(int* own, int* children)
{
    int* pOwn = own;
    int* pChildren = children;
    *own = 0;
    *children = 0;
    ((Graphics::MaterialParam*)this)->Graphics::MaterialParam::GetMemoryFootprint((int*)&own, (int*)&children);
    *pOwn += (unsigned int)own + 0x80;
    *pChildren += (unsigned int)children;
}
