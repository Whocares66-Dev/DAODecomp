// Candidate for 0x004FA240 Multithreading::SynchSafePointerListBase::IsUnreferenced. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Multithreading {
class SynchSafePointerListBase {
public:
    int pad0[5];
    unsigned int strongCount;
    bool IsUnreferenced() const;
};
}

// FUNCTION: 0x004FA240
bool Multithreading::SynchSafePointerListBase::IsUnreferenced() const
{
    if (strongCount == 0)
        return true;
    return false;
}
