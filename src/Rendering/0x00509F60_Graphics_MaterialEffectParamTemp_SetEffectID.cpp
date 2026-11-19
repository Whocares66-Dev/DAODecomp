// Candidate for 0x00509F60 Graphics::MaterialEffectParamTemp::SetEffectID. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
};
}

namespace Graphics {
class MaterialEffectParamTemp {
public:
    int pad0[0x17];
    std::wstring effectID;
    void SetEffectID(const std::wstring& value);
};
}

// FUNCTION: 0x00509F60
void Graphics::MaterialEffectParamTemp::SetEffectID(const std::wstring& value) {
    effectID = value;
}
