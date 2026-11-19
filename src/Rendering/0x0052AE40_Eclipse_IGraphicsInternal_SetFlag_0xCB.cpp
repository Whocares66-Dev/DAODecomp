// Candidate for 0x0052AE40 Eclipse::IGraphicsInternal::SetFlag_0xCB. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xCB];
    bool flagCB;
    void SetFlag_0xCB(bool value);
};
}

// FUNCTION: 0x0052AE40
void Eclipse::IGraphicsInternal::SetFlag_0xCB(bool value)
{
    flagCB = value;
}
