// Candidate for 0x00A6E230 FUN_00A6E230. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// FUNCTION: 0x00A6E230
void* operator_new(unsigned int size);
void* FUN_00A6E230(int unused, int count, int width)
{
    return operator_new(count * width * 2);
}
