// Candidate for 0x00509F80 Graphics::MaterialEffectParamTemp::SetStage.

class String {
public:
    unsigned short WideToLongSigned();
};

namespace Graphics {
class MaterialEffectParamTemp {
public:
    int pad0[0x94 / 4];
    unsigned short unk94;
    void SetStage(void* value);
};
}

// FUNCTION: 0x00509F80
void Graphics::MaterialEffectParamTemp::SetStage(void* value) {
    unsigned short r = ((String*)value)->WideToLongSigned();
    unk94 = r;
}
