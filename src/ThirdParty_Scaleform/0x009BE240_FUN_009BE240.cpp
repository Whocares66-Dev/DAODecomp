// Candidate for 0x009BE240 FUN_009BE240. Check: python tools/daocheck.py <this file>

struct Inner {
    unsigned char flag;
    void FUN_00983360();
};

struct Outer {
    int pad;
    Inner* ptr;
};

// FUNCTION: 0x009BE240
void FUN_009BE240(Outer* o)
{
    Inner* p = o->ptr;
    p->FUN_00983360();
    p->flag = 0;
}
