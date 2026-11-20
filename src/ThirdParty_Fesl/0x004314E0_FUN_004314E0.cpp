// Candidate for 0x004314E0 FUN_004314E0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Fesl {
class FeslDate {
public:
    void __thiscall FeslDate_reset();
};
}

// FUNCTION: 0x004314E0
void Fesl::FeslDate::FeslDate_reset()
{
    *(void **)((char *)this + 0x148) = (void *)0x00AE8840;
}
