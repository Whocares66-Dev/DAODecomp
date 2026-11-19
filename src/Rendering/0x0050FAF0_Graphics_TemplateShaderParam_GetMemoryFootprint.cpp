namespace Graphics {
class MaterialParam {
public:
    void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};

template <class T>
class TemplateShaderParam {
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

// FUNCTION: 0x0050FAF0
template <>
void Graphics::TemplateShaderParam<float>::GetMemoryFootprint(unsigned int* own, unsigned int* children)
{
    unsigned int* pOwn = own;
    unsigned int* pChildren = children;
    *own = 0;
    *children = 0;
    ((Graphics::MaterialParam*)this)->GetMemoryFootprint((unsigned int*)&own, (unsigned int*)&children);
    *pOwn += (unsigned int)own + 0x30;
    *pChildren += (unsigned int)children;
}
