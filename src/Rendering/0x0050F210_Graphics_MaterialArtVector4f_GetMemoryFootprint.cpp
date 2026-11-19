// Candidate for 0x0050F210 Graphics::MaterialArtVector4f::GetMemoryFootprint.

namespace Graphics {
class MaterialArtVector4f {
public:
    void GetMemoryFootprint(unsigned int* own, unsigned int* children);
};
}

// FUNCTION: 0x0050F210
void Graphics::MaterialArtVector4f::GetMemoryFootprint(unsigned int* own, unsigned int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x28;
}
