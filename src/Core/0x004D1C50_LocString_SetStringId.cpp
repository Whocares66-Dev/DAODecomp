// Candidate for 0x004D1C50 LocString::SetStringId. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class LocString {
public:
    void* SetStringId(unsigned int stringId);
    void Reset();
    char pad0[4];
    unsigned int stringId;
};

// FUNCTION: 0x004D1C50
void* LocString::SetStringId(unsigned int stringId)
{
    Reset();
    this->stringId = stringId;
    return this;
}
