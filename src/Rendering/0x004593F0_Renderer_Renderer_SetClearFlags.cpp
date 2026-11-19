// Candidate for 0x004593F0 Renderer::Renderer::SetClearFlags. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class Renderer {
public:
    int pad0[0x48 / 4];
    unsigned int unk48;
    void SetClearFlags(unsigned int* flags);
};
}

// FUNCTION: 0x004593F0
void Renderer::Renderer::SetClearFlags(unsigned int* flags)
{
    unk48 = *flags;
}
