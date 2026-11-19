// Candidate for 0x00509390 Graphics::MaterialParamTemp::SetUsage. Check: python tools/daocheck.py <this file>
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
        char pad0[0xb8];
        std::wstring usage;
        void SetUsage(const std::wstring& v);
    };
}

// FUNCTION: 0x00509390
void Graphics::MaterialParamTemp::SetUsage(const std::wstring& v)
{
    usage = v;
}
