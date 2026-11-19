// Candidate for 0x00527770 Eclipse::IGraphicsInternal::SetFlag_0xC6. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xC6];
    bool field_0xC6;
    void SetFlag_0xC6(bool value);
};
}

// FUNCTION: 0x00527770
void Eclipse::IGraphicsInternal::SetFlag_0xC6(bool value)
{
    field_0xC6 = value;
}
