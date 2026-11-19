// Candidate for 0x007C2060 CCSoundObject::SetAddToAreaFlag. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCSoundObject {
public:
    int pad0[297];      // 0x000..0x4A3
    bool unk4A4;        // 0x4A4

    void SetAddToAreaFlag(bool flag);
};

// FUNCTION: 0x007C2060
void CCSoundObject::SetAddToAreaFlag(bool flag)
{
    unk4A4 = flag;
}
