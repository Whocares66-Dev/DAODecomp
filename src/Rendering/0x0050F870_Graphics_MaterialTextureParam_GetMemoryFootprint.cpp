#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)
namespace Graphics {


class MaterialTextureParam : public MaterialParam {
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

// FUNCTION: 0x0050F870
void Graphics::MaterialTextureParam::GetMemoryFootprint(int* own, int* children)
{
    int* o = own;
    int* c = children;
    *o = 0;
    *c = 0;
    MaterialParam::GetMemoryFootprint((int*)&own, (int*)&children);
    *o += (unsigned int)own + 0x48;
    *c += (unsigned int)children;
}
