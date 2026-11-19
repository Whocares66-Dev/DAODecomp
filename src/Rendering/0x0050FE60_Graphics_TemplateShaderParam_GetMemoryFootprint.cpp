namespace Math {
struct Color4f { float c[4]; };
}

namespace Graphics {
class MaterialParam {
public:
    void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};

__declspec(noinline) void MaterialParam::GetMemoryFootprint(unsigned int* own, unsigned int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x24;
}

template <class T>
class TemplateShaderParam;

template <>
class TemplateShaderParam<Math::Color4f> : public MaterialParam {
public:
    void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
};
}

// FUNCTION: 0x0050FE60
void Graphics::TemplateShaderParam<Math::Color4f>::GetMemoryFootprint(unsigned int* bytes, unsigned int* other)
{
    unsigned int* pb = bytes;
    unsigned int* po = other;
    *pb = 0;
    *po = 0;
    MaterialParam::GetMemoryFootprint((unsigned int*)&bytes, (unsigned int*)&other);
    *pb = *pb + (unsigned int)bytes + 0x3c;
    *po = *po + (unsigned int)other;
}
