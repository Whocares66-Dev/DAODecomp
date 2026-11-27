#include "Graphics/TemplateShaderParamRef.h"
#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
namespace Math {
class Vector4f;
}



__declspec(noinline) void Graphics::MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
}

// FUNCTION: 0x00510410
template<>
void Graphics::TemplateShaderParamRef<Math::Vector4f>::GetMemoryFootprint(int* bytes, int* other)
{
    int* b = bytes;
    int* o = other;
    *b = 0;
    *o = 0;
    MaterialParam::GetMemoryFootprint((int*)&bytes, (int*)&other);
    *b = *b + (unsigned int)bytes + 0x60;
    *o = *o + (unsigned int)other;
}
