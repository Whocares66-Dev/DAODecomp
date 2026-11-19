class String {
public:
    float WideToFloat();
};

namespace Graphics {
class MaterialArtFloat {
public:
    int pad0[6];
    float unk18;
    void SetMax(void* text);
};
}

// FUNCTION: 0x0050F1C0
void Graphics::MaterialArtFloat::SetMax(void* text) {
    unk18 = ((String*)text)->WideToFloat();
}
