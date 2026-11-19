// Candidate for 0x0050F180 Graphics::MaterialArtFloat::SetDefault. Check: python tools/daocheck.py <this file>

class String {
public:
    float WideToFloat();
};

namespace Graphics {
    class MaterialArtFloat {
    public:
        int pad0;
        bool flag4;
        char pad5[0xB];
        float unk10;
        void SetDefault(void* text);
    };
}

// FUNCTION: 0x0050F180
void Graphics::MaterialArtFloat::SetDefault(void* text)
{
    unk10 = ((String*)text)->WideToFloat();
    flag4 = true;
}
