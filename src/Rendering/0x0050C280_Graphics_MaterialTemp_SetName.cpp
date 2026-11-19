// Candidate for 0x0050C280 Graphics::MaterialTemp::SetName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
};
}

namespace Graphics {
class MaterialTemp {
public:
    char pad0[0x18];
    std::wstring name;
    void SetName(const std::wstring& n);
};
}

// FUNCTION: 0x0050C280
void Graphics::MaterialTemp::SetName(const std::wstring& n)
{
    name = n;
}
