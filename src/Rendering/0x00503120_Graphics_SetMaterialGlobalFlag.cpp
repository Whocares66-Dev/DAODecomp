// Candidate for 0x00503120 Graphics::SetMaterialGlobalFlag. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

extern bool g_materialGlobalFlag;

namespace Graphics {
void SetMaterialGlobalFlag(bool value);
}

// FUNCTION: 0x00503120
void Graphics::SetMaterialGlobalFlag(bool value)
{
    g_materialGlobalFlag = value;
}
