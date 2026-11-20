// Candidate for 0x00972550 FUN_00972550. Check: python tools/daocheck.py <this file>

// Stand-in for the object: a 12-bit value at +4, a flag byte at +6 (0x10 = scale by 1/16).
struct SfxStub {
    char pad0[4];
    unsigned short value;
    unsigned char flags;
};

// Returns the 12-bit value as a float, divided by 16 when flags & 0x10 is set.
// FUNCTION: 0x00972550
float __fastcall FUN_00972550(SfxStub* self)
{
    unsigned int v = self->value & 0xfff;
    if ((self->flags & 0x10) == 0)
        return (float)v;
    float f = (float)v;
    float r = (float)((double)f * 0.0625);
    return r;
}
