// Candidate for 0x009BD0A0 FUN_009BD0A0. Check: python tools/daocheck.py <this
// file> Put the declarations it needs above (classes, callees, globals), then
// the function.

struct GASLoadVarsObject
{
    int pad0;
    unsigned unk4;
    unsigned unk8;
    GASLoadVarsObject *GASLoadVarsObject_ctor(int arg);
};
void *__stdcall Alloc(unsigned int size);

// FUNCTION: 0x009BD0A0
GASLoadVarsObject *__stdcall FUN_009BD0A0(int arg)
{
    GASLoadVarsObject *p = (GASLoadVarsObject *)Alloc(0x40);
    if (p)
    {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return p->GASLoadVarsObject_ctor(arg);
    }
    return 0;
}
