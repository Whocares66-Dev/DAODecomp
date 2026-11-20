// Candidate for 0x004193C0 FUN_004193C0.

// FUNCTION: 0x004193C0
unsigned __stdcall FUN_004193C0(unsigned kind, unsigned value)
{
    switch (kind) {
    case 8:
    case 9:
    case 100:
        return value;
    case 1:
        return value * 4;
    case 2:
        return (value * 3 + 3) & 0xfffffffc;
    default:
        return 0;
    }
}
