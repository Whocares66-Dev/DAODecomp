// Candidate for 0x005093A0 Graphics::MaterialPassTemp::SetPixelShader. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
};
}

namespace Graphics {
class MaterialPassTemp {
public:
    int pad0[0x10];        // 0x00..0x3F
    std::wstring unk40;    // 0x40: the wstring assigned by SetPixelShader
    void SetPixelShader(const std::wstring& value);
};
}

// FUNCTION: 0x005093A0
void Graphics::MaterialPassTemp::SetPixelShader(const std::wstring& value)
{
    unk40 = value;
}
