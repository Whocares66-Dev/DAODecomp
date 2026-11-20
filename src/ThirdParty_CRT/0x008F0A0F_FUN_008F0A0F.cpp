// Candidate for 0x008F0A0F FUN_008F0A0F. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

extern "C" void _unlock(int);

// FUNCTION: 0x008F0A0F
void FUN_008F0A0F()
{
    _unlock(10);
}
