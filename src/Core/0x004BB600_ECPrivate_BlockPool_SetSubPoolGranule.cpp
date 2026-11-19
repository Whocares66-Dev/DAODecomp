// Candidate for 0x004BB600 ECPrivate::BlockPool::SetSubPoolGranule. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECPrivate {
class BlockPool {
public:
    int pad0[0xEC / 4];
    unsigned int unkEC;
    bool SetSubPoolGranule(unsigned int size);
};
}

// FUNCTION: 0x004BB600
bool ECPrivate::BlockPool::SetSubPoolGranule(unsigned int size)
{
    unkEC = size;
    return true;
}
