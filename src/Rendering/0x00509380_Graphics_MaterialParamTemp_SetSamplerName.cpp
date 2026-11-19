// Candidate for 0x00509380 Graphics::MaterialParamTemp::SetSamplerName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    int data[4];
    wstring& operator=(const wstring& other);
};
}

namespace Graphics {
class MaterialParamTemp {
public:
    int pad0[0x27];              // 0x00..0x9B
    std::wstring samplerName;    // 0x9C
    void SetSamplerName(const std::wstring& value);
};
}

// FUNCTION: 0x00509380
void Graphics::MaterialParamTemp::SetSamplerName(const std::wstring& value)
{
    samplerName = value;
}
