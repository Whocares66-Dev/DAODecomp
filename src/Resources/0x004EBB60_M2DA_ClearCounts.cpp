// Candidate for 0x004EBB60 M2DA::ClearCounts. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class M2DA {
public:
    int pad0[0x10];
    int unk40;
    int unk44;
    unsigned char unk48;
    void ClearCounts();
};

// FUNCTION: 0x004EBB60
void M2DA::ClearCounts()
{
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
}
