// Candidate for 0x004F44C0 Graphics::MaterialStateOverride::Reset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialStateOverride {
public:
    int mode;
    int unk4[6];
    unsigned char dirty;
    void ClearStates();
    void Reset(int m);
};
}

// FUNCTION: 0x004F44C0
void Graphics::MaterialStateOverride::Reset(int m)
{
    ClearStates();
    mode = m;
    dirty = 0;
}
