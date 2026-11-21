#include "../../include/Graphics/MaterialParam.h"

namespace Graphics {
class MaterialParameterNames {
public:
    static void* Get();
    unsigned int GetOrAddId(void* name);
void* GetName(unsigned int id);
};
}

// From src/Rendering/0x0050F810_Graphics_MaterialParam_SetName.cpp
// FUNCTION: 0x0050F810
void Graphics::MaterialParam::SetName(void* name)
{
    void* names = Graphics::MaterialParameterNames::Get();
    nameId = ((Graphics::MaterialParameterNames*)names)->GetOrAddId(name);
}

// From src/Rendering/0x0050F830_Graphics_MaterialParam_GetName.cpp
// FUNCTION: 0x0050F830
void* Graphics::MaterialParam::GetName()
{
    void* names = Graphics::MaterialParameterNames::Get();
    return ((Graphics::MaterialParameterNames*)names)->GetName(nameId);
}

// From src/Rendering/0x0050F850_Graphics_MaterialParam_GetMemoryFootprint.cpp
// FUNCTION: 0x0050F850
void Graphics::MaterialParam::GetMemoryFootprint(unsigned int* own, unsigned int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}

// From src/Rendering/0x0050FA20_Graphics_MaterialParam_MaterialParam.cpp
// FUNCTION: 0x0050FA20
Graphics::MaterialParam::MaterialParam(int kind)
{
    unsigned short ff = 0xffff;
    nameId = (short)ff;
    s10 = ff;
    s12 = ff;
    unk8 = 0;
    unkC = 0;
    s14 = 0;
    s1A = 0;
    flag1C = 0;
    flag = 0;
    s16 = ff;
    s18 = ff;
    usage = kind;
}

// From src/Rendering/0x005107F0_Graphics_MaterialParam_GetSamplerName.cpp
// FUNCTION: 0x005107F0
std::string Graphics::MaterialParam::GetSamplerName() const
{
    return std::string("");
}
