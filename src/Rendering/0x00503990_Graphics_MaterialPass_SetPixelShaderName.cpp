// Candidate for 0x00503990 Graphics::MaterialPass::SetPixelShaderName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    void* operator=(void* s);
};
}

namespace Graphics {
class MaterialPass {
public:
    char pad0[0x20];
    std::wstring pixelShaderName;
    void* SetPixelShaderName(void* name);
};
}

// FUNCTION: 0x00503990
void* Graphics::MaterialPass::SetPixelShaderName(void* name) {
    return pixelShaderName.operator=(name);
}
