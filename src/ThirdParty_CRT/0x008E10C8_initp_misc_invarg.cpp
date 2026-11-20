// Candidate for 0x008E10C8 _initp_misc_invarg. Check: python tools/daocheck.py <this file>

extern int DAT_00C3EE98;

// FUNCTION: 0x008E10C8
void _initp_misc_invarg(int value)
{
    DAT_00C3EE98 = value;
}
