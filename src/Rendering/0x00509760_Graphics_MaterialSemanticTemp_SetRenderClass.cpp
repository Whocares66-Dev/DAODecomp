// Candidate for 0x00509760 Graphics::MaterialSemanticTemp::SetRenderClass. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* value);
};
}

namespace Graphics {
class MaterialSemanticTemp {
public:
    char pad0[0x24];
    ECBase::ECString renderClass;
    void SetRenderClass(wchar_t* value);
};
}

// FUNCTION: 0x00509760
void Graphics::MaterialSemanticTemp::SetRenderClass(wchar_t* value)
{
    renderClass.Assign(value);
}
