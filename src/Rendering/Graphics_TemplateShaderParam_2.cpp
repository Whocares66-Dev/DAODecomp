#include "Graphics/TemplateShaderParam.h"
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)

namespace Math {

}



__declspec(noinline) void Graphics::MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}

namespace Math { struct Matrix4x4f; }

// The destructor stores its own vftable and then calls MaterialParam's out-of-line destructor (0x00815870,
// one body with the out-of-line copy of IMemoryFootprint's inline destructor).

namespace Math { struct Vector4f; }

// The destructor stores its own vftable and then calls MaterialParam's out-of-line destructor (0x00815870,
// one body with the out-of-line copy of IMemoryFootprint's inline destructor).

namespace Math { struct Color4f; }

// The destructor stores its own vftable and then calls MaterialParam's out-of-line destructor (0x00815870,
// one body with the out-of-line copy of IMemoryFootprint's inline destructor).

// From src/Rendering/0x0050FBB0_Graphics_TemplateShaderParam_TemplateShaderParam.cpp
// FUNCTION: 0x0050FBB0
template<> Graphics::TemplateShaderParam<float>::~TemplateShaderParam() {}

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

// From src/Rendering/0x0050FD00_Graphics_TemplateShaderParam_TemplateShaderParam.cpp
// FUNCTION: 0x0050FD00
template<> Graphics::TemplateShaderParam<Math::Matrix4x4f>::~TemplateShaderParam() {}

// From src/Rendering/0x0050FDD0_Graphics_TemplateShaderParam_TemplateShaderParam.cpp
// FUNCTION: 0x0050FDD0
template<> Graphics::TemplateShaderParam<Math::Vector4f>::~TemplateShaderParam() {}

// From src/Rendering/0x0050FEA0_Graphics_TemplateShaderParam_TemplateShaderParam.cpp
// FUNCTION: 0x0050FEA0
template<> Graphics::TemplateShaderParam<Math::Color4f>::~TemplateShaderParam() {}
