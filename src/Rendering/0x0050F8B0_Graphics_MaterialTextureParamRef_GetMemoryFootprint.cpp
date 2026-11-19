namespace Graphics {
class MaterialParam {
public:
    void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};
class MaterialTextureParamRef {
public:
    virtual void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};
}

namespace Graphics {
// body of the callee, so the compiler knows what it clobbers
__declspec(noinline) void MaterialParam::GetMemoryFootprint(unsigned int* own, unsigned int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}
}

// FUNCTION: 0x0050F8B0
void Graphics::MaterialTextureParamRef::GetMemoryFootprint(unsigned int* own, unsigned int* children)
{
    unsigned int* o = own;
    unsigned int* c = children;
    *o = 0;
    *c = 0;
    reinterpret_cast<Graphics::MaterialParam*>(this)->GetMemoryFootprint((unsigned int*)&own, (unsigned int*)&children);
    *o += 0x4c + (unsigned int)own;
    *c += (unsigned int)children;
}
