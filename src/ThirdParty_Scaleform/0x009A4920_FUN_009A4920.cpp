// Candidate for 0x009A4920 FUN_009A4920. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

void FUN_009A4170(int first, int second);
void FUN_009A4200(int first, int second);

// FUNCTION: 0x009A4920
// Forwards the same two arguments to both helper functions.
void FUN_009A4920(int first, int second)
{
    FUN_009A4170(first, second);
    FUN_009A4200(first, second);
}
