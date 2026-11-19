// Candidate for 0x00509FA0 Graphics::MaterialEffectParamTemp::SetSamplerName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    int data[4];
    wstring& operator=(const wstring& other);
};
}

namespace Graphics {
class MaterialEffectParamTemp {
public:
    int pad0[0x98 / 4];          // 0x00..0x97
    std::wstring samplerName;    // 0x98
    void SetSamplerName(const std::wstring& value);
};
}

// FUNCTION: 0x00509FA0
void Graphics::MaterialEffectParamTemp::SetSamplerName(const std::wstring& value)
{
    samplerName = value;
}
