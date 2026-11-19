// Candidate for 0x00527750 Eclipse::IGraphicsInternal::SetFlag_BF7B74. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Stub {
void SetByte_0xBF7B74(bool value);
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void SetFlag_BF7B74(bool value);
};
}

// FUNCTION: 0x00527750
void Eclipse::IGraphicsInternal::SetFlag_BF7B74(bool value)
{
    Stub::SetByte_0xBF7B74(value);
}
