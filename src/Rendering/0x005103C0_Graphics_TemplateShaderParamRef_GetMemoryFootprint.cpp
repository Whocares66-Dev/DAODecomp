#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
namespace Graphics {


template<class T>
class TemplateShaderParamRef : public MaterialParam {
public:
    void GetMemoryFootprint(int* bytes, int* other);
};

template<>
class TemplateShaderParamRef<float> : public MaterialParam {
public:
    void GetMemoryFootprint(int* bytes, int* other);
};
}

__declspec(noinline) void Graphics::MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
}

// FUNCTION: 0x005103C0
void Graphics::TemplateShaderParamRef<float>::GetMemoryFootprint(int* bytes, int* other)
{
    int* b = bytes;
    int* o = other;
    *b = 0;
    *o = 0;
    MaterialParam::GetMemoryFootprint((int*)&bytes, (int*)&other);
    *b = *b + (unsigned int)bytes + 0x34;
    *o = *o + (unsigned int)other;
}
