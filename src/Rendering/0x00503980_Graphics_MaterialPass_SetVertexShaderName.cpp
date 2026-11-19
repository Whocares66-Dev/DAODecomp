// Candidate for 0x00503980 Graphics::MaterialPass::SetVertexShaderName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
struct wstring {
    void* operator=(const wchar_t* s);
};
}

namespace Graphics {
class MaterialPass {
public:
    int unk0;
    std::wstring vertexShaderName;
    void* SetVertexShaderName(const wchar_t* name);
};
}

// FUNCTION: 0x00503980
void* Graphics::MaterialPass::SetVertexShaderName(const wchar_t* name)
{
    return vertexShaderName = name;
}
