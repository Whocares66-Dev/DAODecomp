// Candidate for 0x004EC900 M2DA::Reset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class M2DA {
public:
    void Clear();
    bool Reset();
};

// FUNCTION: 0x004EC900
bool M2DA::Reset()
{
    Clear();
    return true;
}
