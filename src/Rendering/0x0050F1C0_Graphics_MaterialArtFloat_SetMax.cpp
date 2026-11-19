// Candidate for 0x0050F1C0 Graphics::MaterialArtFloat::SetMax. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ScriptBackend {
public:
    float ForScript_StringToFloat();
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
    unk18 = ((ScriptBackend*)text)->ForScript_StringToFloat();
}
