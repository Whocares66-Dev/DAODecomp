// Candidate for 0x0050F1A0 Graphics::MaterialArtFloat::SetMin. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ScriptBackend {
public:
    float ForScript_StringToFloat();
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
    min = ((ScriptBackend*)text)->ForScript_StringToFloat();
}
