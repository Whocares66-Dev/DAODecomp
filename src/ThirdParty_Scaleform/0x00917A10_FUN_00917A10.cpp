// Candidate for 0x00917A10 FUN_00917A10. Check: python tools/daocheck.py <this file>

struct Holder {
    char pad0[0x10];
    int unk10;
};

// FUNCTION: 0x00917A10
int __stdcall FUN_00917A10(Holder* p)
{
    return p->unk10 + 0xc;
}
