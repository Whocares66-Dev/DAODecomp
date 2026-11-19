// Candidate for 0x00509610 Graphics::MaterialPassTemp::SetVertexShader. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    wstring& operator=(const wstring& right);
};
}

namespace Graphics {
class MaterialPassTemp {
public:
    int pad0[9];                 // 0x00..0x23
    std::wstring vertexShader;   // 0x24
    void SetVertexShader(const std::wstring& value);
};
}

// FUNCTION: 0x00509610
void Graphics::MaterialPassTemp::SetVertexShader(const std::wstring& value)
{
    vertexShader = value;
}
