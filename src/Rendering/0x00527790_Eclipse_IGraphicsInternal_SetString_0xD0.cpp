// Candidate for 0x00527790 Eclipse::IGraphicsInternal::SetString_0xD0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
class wstring {
public:
    void * operator=(void * value);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xD0];
    std::wstring text;
    void * SetString_0xD0(void * value);
};
}

// FUNCTION: 0x00527790
void * Eclipse::IGraphicsInternal::SetString_0xD0(void * value)
{
    return text = value;
}
