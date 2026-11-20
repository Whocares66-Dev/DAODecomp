// Candidate for 0x00426AB0 FUN_00426AB0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class FeslTimer
{
public:
    char pad0[0x10];
    int unk10;
    char pad14[5];
    unsigned char unk19;
    void SetTimeout(int timeout);
};

// FUNCTION: 0x00426AB0
void FeslTimer::SetTimeout(int timeout)
{
    unk19 = 1;
    unk10 = 0x3A980;
    if ((unsigned int)timeout > 0)
        unk10 = timeout;
}
