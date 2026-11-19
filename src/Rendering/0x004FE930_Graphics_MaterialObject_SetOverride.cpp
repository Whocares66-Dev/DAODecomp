// Candidate for 0x004FE930 Graphics::MaterialObject::SetOverride. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
};
}

namespace Graphics {
struct MaterialObject {
    int pad0[0x38 / 4];
    std::wstring overrideName;
    void SetOverride(const std::wstring& name);
};
}

// FUNCTION: 0x004FE930
void Graphics::MaterialObject::SetOverride(const std::wstring& name)
{
    overrideName = name;
}
