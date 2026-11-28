// Candidate for 0x00862830 initUpdatePosition. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

void __cdecl normal_updatePosition(void *enc, void *ptr, void *end, void *pos);

// FUNCTION: 0x00862830
void __cdecl initUpdatePosition(void *enc, void *ptr, void *end, void *pos)
{
    enc = (void *)0x00B2C6E0;
    normal_updatePosition(enc, ptr, end, pos);
}
