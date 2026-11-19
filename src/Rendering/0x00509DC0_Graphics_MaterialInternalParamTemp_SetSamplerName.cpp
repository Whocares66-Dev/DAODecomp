// Candidate for 0x00509DC0 Graphics::MaterialInternalParamTemp::SetSamplerName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    int data[4];
    wstring& operator=(const wstring& other);
};
}

namespace Graphics {
class MaterialInternalParamTemp {
public:
    int pad0[0x11];              // 0x00..0x43
    std::wstring samplerName;    // 0x44
    void SetSamplerName(const std::wstring& value);
};
}

// FUNCTION: 0x00509DC0
void Graphics::MaterialInternalParamTemp::SetSamplerName(const std::wstring& value)
{
    samplerName = value;
}
