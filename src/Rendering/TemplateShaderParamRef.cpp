#include "Graphics/TemplateShaderParamRef.h"

namespace Graphics {

// The footprint callers keep a pointer in EDX across this out-of-line call.
__declspec(noinline) void MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own += 0x24;
}

// FUNCTION: 0x005103C0
template<>
void TemplateShaderParamRef<float>::GetMemoryFootprint(int* own, int* children)
{
    int baseSize;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseSize, &baseChildren);
    *own += baseSize + 0x34;
    *children += baseChildren;
}

// FUNCTION: 0x00510410
template<>
void TemplateShaderParamRef<Math::Vector4f>::GetMemoryFootprint(int* own, int* children)
{
    int baseSize;
    int baseChildren;
    *own = 0;
    *children = 0;
    MaterialParam::GetMemoryFootprint(&baseSize, &baseChildren);
    *own += baseSize + 0x60;
    *children += baseChildren;
}

// FUNCTION: 0x005104B0
template<>
void* TemplateShaderParamRef<float>::Create(const void* name)
{
    return new TemplateShaderParamRef<float>(name);
}

// FUNCTION: 0x00510530
template<>
void* TemplateShaderParamRef<Math::Vector4f>::Create(const void* name)
{
    return new TemplateShaderParamRef<Math::Vector4f>(name);
}

}
