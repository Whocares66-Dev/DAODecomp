// Candidate for 0x00509F70 Graphics::MaterialEffectParamTemp::SetResourceID. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
};
}

namespace Graphics {
class MaterialEffectParamTemp {
public:
    void SetResourceID(const std::wstring& value);
private:
    int pad0[0x78 / 4];
    std::wstring unk78;
};
}

// FUNCTION: 0x00509F70
void Graphics::MaterialEffectParamTemp::SetResourceID(const std::wstring& value) {
    unk78 = value;
}
