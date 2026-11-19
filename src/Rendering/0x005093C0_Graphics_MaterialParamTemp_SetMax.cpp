// Candidate for 0x005093C0 Graphics::MaterialParamTemp::SetMax. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
};
}

namespace Graphics {
class MaterialParamTemp {
public:
    int pad0[0x1F];
    std::wstring max;
    void SetMax(const std::wstring& value);
};
}

// FUNCTION: 0x005093C0
void Graphics::MaterialParamTemp::SetMax(const std::wstring& value) {
    max = value;
}
