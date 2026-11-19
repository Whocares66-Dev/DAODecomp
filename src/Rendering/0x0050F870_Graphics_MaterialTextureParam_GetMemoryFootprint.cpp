namespace Graphics {
class MaterialParam {
public:
    void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};

class MaterialTextureParam : public MaterialParam {
public:
    void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};
}

__declspec(noinline) void Graphics::MaterialParam::GetMemoryFootprint(unsigned int* own, unsigned int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}

// FUNCTION: 0x0050F870
void Graphics::MaterialTextureParam::GetMemoryFootprint(unsigned int* own, unsigned int* children)
{
    unsigned int* o = own;
    unsigned int* c = children;
    *o = 0;
    *c = 0;
    MaterialParam::GetMemoryFootprint((unsigned int*)&own, (unsigned int*)&children);
    *o += (unsigned int)own + 0x48;
    *c += (unsigned int)children;
}
