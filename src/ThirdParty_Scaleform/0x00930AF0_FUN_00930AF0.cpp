extern void FUN_009309B0(int, int, int, const int*);
extern int DAT_00B4A29C;

// Forwards three values and a fixed data reference to the Scaleform helper.
// FUNCTION: 0x00930AF0
void FUN_00930AF0(int a, int b, int c)
{
    FUN_009309B0(a, b, c, &DAT_00B4A29C);
}
