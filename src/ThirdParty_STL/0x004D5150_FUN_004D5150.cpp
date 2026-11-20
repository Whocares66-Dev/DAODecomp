// Candidate for 0x004D5150 FUN_004D5150. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// FUNCTION: 0x004D5150
bool FUN_004D5150(const int* a, const int* b)
{
    bool b3 = a[3] == b[3];
    bool b2 = a[2] == b[2];
    bool b1 = a[1] == b[1];
    bool b0 = a[0] == b[0];
    return b3 & b2 & b1 & b0;
}
