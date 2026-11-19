// Candidate for 0x0050F1A0 Graphics::MaterialArtFloat::SetMin.

class String {
public:
    float WideToFloat();
};

namespace Graphics {
    class MaterialArtFloat {
    public:
        char pad0[0x14];
        float min;
        void SetMin(void* text);
    };
}

// FUNCTION: 0x0050F1A0
void Graphics::MaterialArtFloat::SetMin(void* text)
{
    min = ((String*)text)->WideToFloat();
}
