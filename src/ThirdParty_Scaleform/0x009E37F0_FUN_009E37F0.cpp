// Candidate for 0x009E37F0 FUN_009E37F0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct GFxStubKeyed {
    char pad0[0x10];
    unsigned int unk10;
};

// FUNCTION: 0x009E37F0
bool FUN_009E37F0(GFxStubKeyed* a, GFxStubKeyed* b)
{
    return a->unk10 < b->unk10;
}
