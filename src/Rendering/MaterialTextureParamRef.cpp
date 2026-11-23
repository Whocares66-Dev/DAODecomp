#include "../../include/Graphics/MaterialTextureParamRef.h"

namespace Graphics {
__declspec(noinline) void MaterialParam::GetMemoryFootprint(int* own, int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}
}

// From src/Rendering/0x0050F8B0_Graphics_MaterialTextureParamRef_GetMemoryFootprint.cpp
// FUNCTION: 0x0050F8B0
void Graphics::MaterialTextureParamRef::GetMemoryFootprint(int* own, int* children)
{
    int* o = own;
    int* c = children;
    *o = 0;
    *c = 0;
    reinterpret_cast<Graphics::MaterialParam*>(this)->MaterialParam::GetMemoryFootprint((int*)&own, (int*)&children);
    *o += 0x4c + (unsigned int)own;
    *c += (unsigned int)children;
}

// From src/Rendering/0x00510760_Graphics_MaterialTextureParamRef_Create.cpp
// FUNCTION: 0x00510760
void* Graphics::MaterialTextureParamRef::Create(void* name, void* samplerName, unsigned short stage)
{
    return new MaterialTextureParamRef(stage, name, samplerName);
}


