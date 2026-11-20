// Candidate for 0x0041E160 FUN_0041E160. Check: python tools/daocheck.py <this file>

// FUNCTION: 0x0041E160
int FUN_0041E160(unsigned value)
{
    switch (value)
    {
    case 1: return 0;
    case 2: return 1;
    case 4: return 2;
    case 8: return 3;
    case 16: return 4;
    case 32: return 5;
    case 64: return 6;
    default: return 0;
    }
}
