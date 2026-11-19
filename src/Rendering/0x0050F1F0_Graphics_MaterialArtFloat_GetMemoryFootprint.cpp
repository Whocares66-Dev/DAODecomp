// Candidate for 0x0050F1F0 Graphics::MaterialArtFloat::GetMemoryFootprint.

namespace Graphics {
    class MaterialArtFloat {
    public:
        char pad0[0x1c];
        void GetMemoryFootprint(unsigned int* own, unsigned int* children);
    };
}

// FUNCTION: 0x0050F1F0
void Graphics::MaterialArtFloat::GetMemoryFootprint(unsigned int* own, unsigned int* children)
{
    *own = 0;
    *children = 0;
    *own = *own + 0x1c;
}
