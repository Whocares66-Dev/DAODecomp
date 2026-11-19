// Candidate for 0x00527780 Eclipse::IGraphicsInternal::SetFlag_0xC7. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xC7];
    bool field_0xC7;
    void SetFlag_0xC7(bool value);
};
}

// FUNCTION: 0x00527780
void Eclipse::IGraphicsInternal::SetFlag_0xC7(bool value)
{
    field_0xC7 = value;
}
