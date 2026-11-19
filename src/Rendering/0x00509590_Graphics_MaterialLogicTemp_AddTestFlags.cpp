// Candidate for 0x00509590 Graphics::MaterialLogicTemp::AddTestFlags. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class MaterialLogicTemp {
public:
    char pad0[0x34];
    unsigned int unk34;
    void AddTestFlags(unsigned int flags);
};
}

// FUNCTION: 0x00509590
void Graphics::MaterialLogicTemp::AddTestFlags(unsigned int flags)
{
    unk34 |= flags;
}
