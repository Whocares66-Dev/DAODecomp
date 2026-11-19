namespace Graphics {
class MaterialParam {
public:
    void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};

template<class T>
class TemplateShaderParamRef : public MaterialParam {
public:
    void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
};

template<>
class TemplateShaderParamRef<float> : public MaterialParam {
public:
    void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
};
}

__declspec(noinline) void Graphics::MaterialParam::GetMemoryFootprint(unsigned int* own, unsigned int* children)
{
    *own = 0;
    *children = 0;
}

// FUNCTION: 0x005103C0
void Graphics::TemplateShaderParamRef<float>::GetMemoryFootprint(unsigned int* bytes, unsigned int* other)
{
    unsigned int* b = bytes;
    unsigned int* o = other;
    *b = 0;
    *o = 0;
    MaterialParam::GetMemoryFootprint((unsigned int*)&bytes, (unsigned int*)&other);
    *b = *b + (unsigned int)bytes + 0x34;
    *o = *o + (unsigned int)other;
}
