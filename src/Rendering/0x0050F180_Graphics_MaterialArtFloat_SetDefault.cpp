// Candidate for 0x0050F180 Graphics::MaterialArtFloat::SetDefault. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ScriptBackend {
public:
    float ForScript_StringToFloat();
};

namespace Graphics {
    class MaterialArtFloat {
    public:
        int pad0;
        bool flag4;
        bool pad5, pad6, pad7;
        int pad8[2];
        float unk10;
        void SetDefault(void* text);
    };
}

// FUNCTION: 0x0050F180
void Graphics::MaterialArtFloat::SetDefault(void* text)
{
    unk10 = ((ScriptBackend*)text)->ForScript_StringToFloat();
    flag4 = true;
}
