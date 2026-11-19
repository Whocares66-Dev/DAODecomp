// Candidate for 0x005093B0 Graphics::MaterialParamTemp::SetMin. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
    class wstring {
    public:
        wstring& operator=(const wstring& other);
    };
}

namespace Graphics {
    class MaterialParamTemp {
    public:
        char pad0[0x60];
        std::wstring value;
        void SetMin(const std::wstring& v);
    };
}

// FUNCTION: 0x005093B0
void Graphics::MaterialParamTemp::SetMin(const std::wstring& v)
{
    value = v;
}
