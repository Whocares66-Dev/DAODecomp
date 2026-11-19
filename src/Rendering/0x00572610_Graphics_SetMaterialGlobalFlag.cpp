// Candidate for 0x00572610 Graphics::SetMaterialGlobalFlag. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class Graphics {
public:
    static void SetMaterialGlobalFlag(unsigned value);
    void SetMaterialGlobalFlag(int flag);
};

// FUNCTION: 0x00572610
void Graphics::SetMaterialGlobalFlag(int flag)
{
    SetMaterialGlobalFlag(static_cast<unsigned>(flag));
}
